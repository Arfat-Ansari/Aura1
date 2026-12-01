/*
 * emotion_engine.h - AURA 1 Behavior and Reaction System
 * Arfat Ansari | Nov 2026
 *
 * simple state machine so the robot behaves like a real companion pet
 * reacts to:
 * - petting (touch sensor on top of head -> happy eyes + warm amber pulse + purr)
 * - close objects (laser distance sensor -> curious head tilt + looks at you)
 * - loud noises or table taps (mic / bump -> alert startled reaction)
 * - idle timeout (goes to sleep after 45 seconds of no interaction)
 */

#ifndef AURA_EMOTION_ENGINE_H
#define AURA_EMOTION_ENGINE_H

#include <Arduino.h>
#include <math.h>
#include "kinematics.h"
#include "display_eyes.h"
#include "halo_leds.h"
#include "sensors.h"
#include "voice_synth.h"

enum RobotMood {
    MOOD_IDLE,         // breathing motion, glances around occasionally
    MOOD_LISTENING,    // hears sound, tilts head up to listen
    MOOD_CURIOUS,      // sees something nearby, cocks head left/right
    MOOD_HAPPY,        // getting petted on the head, eyes squint, purrs
    MOOD_STARTLED,     // sudden loud sound or table bump, pulls head back
    MOOD_SLEEPING,     // nobody around, eyes shut, dim LEDs
    MOOD_GESTURE_PLAY, // optical swipe tracking or peek-a-boo game
    MOOD_LOW_BATTERY   // battery below 3.42V, drooping tired eyes and amber alert
};

class AuraEmotionEngine {
private:
    RobotMood currentMood;
    uint32_t stateStartTime;
    uint32_t lastInteractionTime;
    uint32_t lastPurrToggleTime;
    bool     purrPhase;
    float    breathPhase;

    // target angles for head servos (degrees)
    float targetPan;
    float targetPitch;
    float targetRoll;
    float moveDuration;
    float soundPanAzimuth;
    float gesturePanOffset;
    float gesturePitchOffset;
    bool  peekabooCovered;
    bool  peekabooRevealed;
    float affectionBias;

public:
    AuraEmotionEngine() :
        currentMood(MOOD_IDLE),
        stateStartTime(0),
        lastInteractionTime(0),
        lastPurrToggleTime(0),
        purrPhase(false),
        breathPhase(0.0f),
        targetPan(0.0f),
        targetPitch(0.0f),
        targetRoll(0.0f),
        moveDuration(0.6f),
        soundPanAzimuth(0.0f),
        gesturePanOffset(0.0f),
        gesturePitchOffset(0.0f),
        peekabooCovered(false),
        peekabooRevealed(false),
        affectionBias(0.0f) {}

    void init(uint32_t now) {
        stateStartTime = now;
        lastInteractionTime = now;
        setMood(MOOD_IDLE, now);
    }

    void setMood(RobotMood newMood, uint32_t now, AuraVoiceSynth *voice = nullptr) {
        if (currentMood == newMood) return;
        currentMood = newMood;
        stateStartTime = now;

        switch (newMood) {
            case MOOD_IDLE:
                moveDuration = 0.85f;
                break;
            case MOOD_LISTENING:
                moveDuration = 0.35f;
                if (voice) voice->play(VOICE_CONFIRM_CHIME, now);
                break;
            case MOOD_CURIOUS:
                moveDuration = 0.50f;
                if (voice) voice->play(VOICE_CURIOUS_TRILL, now);
                break;
            case MOOD_HAPPY:
                moveDuration = 0.40f;
                if (voice) voice->play(VOICE_HAPPY_CHIRP, now);
                break;
            case MOOD_STARTLED:
                moveDuration = 0.16f; // quick jump back
                if (voice) voice->play(VOICE_STARTLED_SQUEAK, now);
                break;
            case MOOD_SLEEPING:
                moveDuration = 1.40f; // slow relaxed drop
                if (voice) voice->play(VOICE_SLEEP_SIGH, now);
                break;
            case MOOD_GESTURE_PLAY:
                moveDuration = 0.28f; // fast responsive tracking
                if (voice) voice->play(VOICE_CURIOUS_TRILL, now);
                break;
            case MOOD_LOW_BATTERY:
                moveDuration = 1.20f; // tired sluggish movement
                if (voice) voice->play(VOICE_SLEEP_SIGH, now);
                break;
        }
    }

    // check sensors and decide if mood should change
    void processPerception(const SensorReadings &sensors, AuraVoiceSynth &voice, uint32_t now) {
        // 1. loud tap or bump gets immediate attention
        if (sensors.tableBumped || sensors.clapDetected) {
            lastInteractionTime = now;
            setMood(MOOD_STARTLED, now, &voice);
            return;
        }

        // 2. petting head takes priority over curiosity
        affectionBias = sensors.affectionCharge;
        if (sensors.headPetted) {
            lastInteractionTime = now;
            if (currentMood != MOOD_HAPPY) {
                setMood(MOOD_HAPPY, now, &voice);
            } else if (!voice.isPlaying()) {
                // keep up gentle purring sound while being continuously stroked
                voice.play(VOICE_PURR_WARBLE, now);
            }
            return;
        }

        // 3. optical gesture interaction (peek-a-boo or hand swipe)
        gesturePanOffset = sensors.gesturePanOffset;
        gesturePitchOffset = sensors.gesturePitchOffset;
        peekabooCovered = sensors.peekabooCovered;
        peekabooRevealed = sensors.peekabooRevealed;

        if (sensors.peekabooCovered || sensors.peekabooRevealed || 
            sensors.activeGesture == GESTURE_SWIPE_RIGHT || sensors.activeGesture == GESTURE_SWIPE_LEFT) {
            lastInteractionTime = now;
            if (currentMood != MOOD_GESTURE_PLAY) {
                setMood(MOOD_GESTURE_PLAY, now, &voice);
            }
            if (sensors.peekabooRevealed && !voice.isPlaying()) {
                voice.play(VOICE_HAPPY_CHIRP, now);
            }
            return;
        }

        // 3. someone talking - lock onto sound direction
        if (sensors.speechDetected) {
            lastInteractionTime = now;
            soundPanAzimuth = sensors.soundAzimuthDeg;
            if (currentMood != MOOD_LISTENING && currentMood != MOOD_HAPPY) {
                setMood(MOOD_LISTENING, now, &voice);
            }
            return;
        }

        // 4. laser distance sensor sees someone close (under 800mm)
        if (sensors.visitorClose) {
            lastInteractionTime = now;
            if (currentMood == MOOD_IDLE || currentMood == MOOD_SLEEPING) {
                setMood(MOOD_CURIOUS, now, &voice);
            }
            return;
        }

        if (sensors.visitorPresent) {
            lastInteractionTime = now;
            if (currentMood == MOOD_SLEEPING) {
                setMood(MOOD_IDLE, now, &voice);
            }
            return;
        }

        // 5. low battery warning state
        if (sensors.isLowBattery && !sensors.isCharging) {
            if (currentMood != MOOD_LOW_BATTERY && currentMood != MOOD_HAPPY) {
                setMood(MOOD_LOW_BATTERY, now, &voice);
            }
            return;
        }

        // timers to fall back to idle or sleep
        uint32_t timeInState = now - stateStartTime;
        uint32_t timeSinceInteraction = now - lastInteractionTime;

        if (currentMood == MOOD_STARTLED) {
            if (timeInState > 1200) {
                setMood(MOOD_LISTENING, now, &voice);
            }
        } else if (currentMood == MOOD_HAPPY) {
            uint32_t happyAfterglowMs = 2000 + (uint32_t)(affectionBias * 3500.0f);
            if (!sensors.headPetted && timeInState > happyAfterglowMs) {
                setMood(MOOD_CURIOUS, now, &voice);
            }
        } else if (currentMood == MOOD_LISTENING) {
            if (timeInState > 4000) {
                setMood(MOOD_CURIOUS, now, &voice);
            }
        } else if (currentMood == MOOD_CURIOUS) {
            if (timeInState > 5000) {
                setMood(MOOD_IDLE, now, &voice);
            }
        } else if (currentMood == MOOD_GESTURE_PLAY) {
            if (timeInState > 2500 && !peekabooCovered) {
                setMood(MOOD_CURIOUS, now, &voice);
            }
        } else if (currentMood == MOOD_IDLE) {
            // go to sleep after 45s of nothing happening
            if (timeSinceInteraction > 45000) {
                setMood(MOOD_SLEEPING, now, &voice);
            }
        }
    }

    // update head servos, eyes, and LEDs based on active mood
    void updateActuators(AuraKinematics &kinematics,
                         AuraEyeEngine &eyeEngine,
                         AuraHaloLEDs &haloLEDs,
                         uint32_t now) {
        switch (currentMood) {
            case MOOD_IDLE: {
                // gentle breathing sway
                breathPhase += 0.035f;
                if (breathPhase > 2.0f * PI) breathPhase -= 2.0f * PI;

                targetPan = sinf(breathPhase * 0.45f) * 12.0f;
                targetPitch = sinf(breathPhase) * 6.5f;
                targetRoll = 0.0f;

                kinematics.setTargetPose(targetPan, targetPitch, targetRoll, moveDuration);
                eyeEngine.setExpression(EXPR_NORMAL);
                eyeEngine.setGaze(sinf(breathPhase * 0.3f) * 14.0f, 0.0f);
                haloLEDs.setEffect(HALO_IDLE_CYAN_BREATHE);
                break;
            }

            case MOOD_LISTENING: {
                // pan neck toward sound azimuth, cock head with curiosity
                targetPan = soundPanAzimuth;
                targetPitch = 6.0f;
                targetRoll = (soundPanAzimuth >= 0.0f) ? 8.5f : -8.5f;
                kinematics.setTargetPose(targetPan, targetPitch, targetRoll, moveDuration);

                eyeEngine.setExpression(EXPR_ALERT);
                eyeEngine.setGaze(soundPanAzimuth * 0.35f, 0.0f);
                haloLEDs.setEffect(HALO_ALERT_ELECTRIC_BLUE);
                break;
            }

            case MOOD_CURIOUS: {
                // curious tilt side to side
                targetPan = sinf((float)now * 0.001f) * 18.0f;
                targetPitch = 10.0f;
                targetRoll = 16.0f;
                kinematics.setTargetPose(targetPan, targetPitch, targetRoll, moveDuration);

                eyeEngine.setExpression(EXPR_CURIOUS);
                haloLEDs.setEffect(HALO_ALERT_ELECTRIC_BLUE);
                break;
            }

            case MOOD_HAPPY: {
                // purr vibration: rapid tiny servo flutter (25 Hz)
                if (now - lastPurrToggleTime >= 20) {
                    purrPhase = !purrPhase;
                    lastPurrToggleTime = now;
                }
                float purr = purrPhase ? 1.6f : -1.6f;

                targetPan = 0.0f;
                targetPitch = -9.0f + (affectionBias * -2.5f) + purr;
                targetRoll = (affectionBias * 5.5f) + purr * 0.7f;
                kinematics.setTargetPose(targetPan, targetPitch, targetRoll, 0.08f);

                eyeEngine.setExpression(EXPR_HAPPY);
                haloLEDs.setEffect(HALO_PET_WARM_AMBER);
                break;
            }

            case MOOD_STARTLED: {
                // pull head back fast
                targetPan = 0.0f;
                targetPitch = 24.0f;
                targetRoll = 0.0f;
                kinematics.setTargetPose(targetPan, targetPitch, targetRoll, moveDuration);

                eyeEngine.setExpression(EXPR_ALERT);
                haloLEDs.setEffect(HALO_ALERT_ELECTRIC_BLUE);
                break;
            }

            case MOOD_SLEEPING: {
                // head rests down, eyes closed, LEDs dim
                targetPan = 0.0f;
                targetPitch = -18.0f;
                targetRoll = 5.0f;
                kinematics.setTargetPose(targetPan, targetPitch, targetRoll, moveDuration);

                eyeEngine.setExpression(EXPR_SLEEPY);
                haloLEDs.setEffect(HALO_IDLE_CYAN_BREATHE);
                break;
            }

            case MOOD_GESTURE_PLAY: {
                if (peekabooCovered) {
                    targetPan = 0.0f;
                    targetPitch = -12.0f;
                    targetRoll = 0.0f;
                    kinematics.setTargetPose(targetPan, targetPitch, targetRoll, moveDuration);
                    eyeEngine.setSquint(1.0f);
                    eyeEngine.setGaze(0.0f, -8.0f);
                    haloLEDs.setEffect(HALO_GESTURE_VIOLET_PULSE);
                } else if (peekabooRevealed) {
                    targetPan = 0.0f;
                    targetPitch = 12.0f;
                    targetRoll = 5.0f;
                    kinematics.setTargetPose(targetPan, targetPitch, targetRoll, moveDuration);
                    eyeEngine.setExpression(EXPR_HAPPY);
                    eyeEngine.setGaze(0.0f, 6.0f);
                    haloLEDs.setEffect(HALO_GESTURE_VIOLET_PULSE);
                } else {
                    // follow hand swipe gesture
                    targetPan = gesturePanOffset;
                    targetPitch = 4.0f + gesturePitchOffset;
                    targetRoll = (gesturePanOffset >= 0.0f) ? 8.0f : -8.0f;
                    kinematics.setTargetPose(targetPan, targetPitch, targetRoll, moveDuration);
                    eyeEngine.setExpression(EXPR_CURIOUS);
                    eyeEngine.setGaze(gesturePanOffset * 0.45f, 0.0f);
                    haloLEDs.setEffect(HALO_GESTURE_VIOLET_PULSE);
                }
                break;
            }

            case MOOD_LOW_BATTERY: {
                // tired drooping head posture
                targetPan = 0.0f;
                targetPitch = -12.0f;
                targetRoll = -3.0f;
                kinematics.setTargetPose(targetPan, targetPitch, targetRoll, moveDuration);

                eyeEngine.setExpression(EXPR_SLEEPY);
                eyeEngine.setSquint(0.65f); // heavy drooping eyelids
                eyeEngine.setGaze(0.0f, -6.0f);
                haloLEDs.setEffect(HALO_PET_WARM_AMBER); // dim amber warning
                break;
            }
        }
    }

    RobotMood getMood() const { return currentMood; }
};

#endif // AURA_EMOTION_ENGINE_H
