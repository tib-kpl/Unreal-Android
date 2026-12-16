// Controller camera assistance, shared policy for v200 and retail 226.
// Does not change the original game's projectile auto-aim or mouse input.
#if defined(__ANDROID__)
// Activity.onResume can precede SDL's event queue initialization.
// Publish the preference atomically so cold launches retain Off/Light/Strong.
#include "AndroidAimSmoothing.h"
static std::atomic<int> AndroidAimRequestedLevel(2);
static INT AndroidAimLevel = -1;
static UBOOL AndroidAimController = 0;
static FLOAT AndroidAimStick = 0.f;
static FLOAT AndroidAimSdlAxes[2] = {0.f,0.f};
static APawn* AndroidAimPrevious = NULL; // compared only against live PawnList entries
static AndroidAimMotion::Axis AndroidAimYawMotion, AndroidAimPitchMotion;
static void AndroidResetAim() {
    AndroidAimPrevious = NULL;
    AndroidAimYawMotion.Reset(); AndroidAimPitchMotion.Reset();
}
extern "C" JNIEXPORT void JNICALL Java_com_ast_unreal_Unreal226Activity_nativeAimAssistSettings(JNIEnv*, jclass, jint Level)
{
    AndroidAimRequestedLevel.store(Clamp<INT>(Level, 0, 3));
}

static INT AndroidAimAngle(INT Angle) { return ((Angle + 32768) & 65535) - 32768; }

static void AndroidApplyAimAssist(UNSDLViewport* V, FLOAT DeltaTime)
{
    INT Requested = AndroidAimRequestedLevel.load();
    if(AndroidAimLevel != Requested) {
        AndroidAimLevel = Requested;
        AndroidResetAim();
        const AndroidAimMotion::Profile& P = AndroidAimMotion::ProfileFor(AndroidAimLevel, false);
        __android_log_print(ANDROID_LOG_INFO, "AndroidAim", "aim assist level=%d cone=%.1f response=%.1f speed=%.1f", AndroidAimLevel, P.cone, P.response, P.speed);
    }
    APlayerPawn* Player = V->Actor;
    if(!AndroidAimLevel || !AndroidAimController || AndroidAimStick > .65f || !Player
        || Player->Health <= 0 || !Player->Weapon || Player->bBehindView || Player->ViewTarget
        || Player->bShowMenu || (Player->myHUD && Player->myHUD->MainMenu))
    { AndroidResetAim(); return; }
    UObject* Console = (UObject*)V->Console;
    if(Console && Console->GetStateFrame() && Console->GetStateFrame()->StateNode)
    {
        FName State = Console->GetStateFrame()->StateNode->GetFName();
        if(State == "Typing" || State == "MenuTyping" || State == "KeyMenuing" || State == "Menuing")
        { AndroidResetAim(); return; }
    }
    const AndroidAimMotion::Profile& Profile = AndroidAimMotion::ProfileFor(AndroidAimLevel, false);
    FVector Eye = Player->Location + FVector(0, 0, Player->EyeHeight);
    FVector Forward = Player->ViewRotation.Vector();
    APawn* Best = NULL;
    FVector BestDirection(0,0,0);
    FLOAT BestScore = -1.f;
    for(APawn* Target = Player->Level->PawnList; Target; Target = Target->nextPawn)
    {
        if(Target == Player || Target->bDeleteMe || Target->bHidden || Target->Health <= 0
            || Target->bIsPlayer || !Target->bProjTarget) continue;
        // Friendly/neutral Nali, animals and companions must not attract the view.
        if(Target->Enemy != Player && (Target->AttitudeToPlayer < 1 || Target->AttitudeToPlayer > 3)) continue;
        FVector Point = Target->Location + FVector(0, 0, Target->CollisionHeight * .35f);
        FVector Direction = Point - Eye;
        FLOAT Distance = Direction.Size();
        // Written so that a NaN position (distance, dot) is rejected: a plain "<" test lets NaN through.
        if(!(Distance >= 1.f && Distance <= 4096.f))
        {
            static UBOOL WarnedInvalid = 0;
            if(!WarnedInvalid && appIsNan(Distance)) {
                WarnedInvalid = 1;
                __android_log_print(ANDROID_LOG_WARN, "AndroidAim", "ignoring a target with an invalid position: %s", TCHAR_TO_ANSI(Target->GetFullName()));
            }
            continue;
        }
        Direction *= 1.f / Distance;
        FLOAT Dot = Forward | Direction;
        UBOOL Previous = Target == AndroidAimPrevious;
        FLOAT Threshold = (FLOAT)cos((Profile.cone + (Previous ? 1.5f : 0.f)) * PI / 180.f);
        FLOAT Score = Dot + (Previous ? .003f : 0.f);
        if(!(Dot >= Threshold) || !(Score > BestScore)) continue;
        FCheckResult Hit(1.f);
        V->Actor->GetLevel()->SingleLineCheck(Hit, Player, Point, Eye, TRACE_AllColliding);
        if(Hit.Time < 1.f && Hit.Actor != Target) continue;
        Best = Target;
        BestScore = Score;
        BestDirection = Point - Eye;
    }
    AndroidAimPrevious = Best;
    if(!Best) { AndroidResetAim(); return; }
    FRotator Aim = BestDirection.Rotation();
    INT Yaw = AndroidAimYawMotion.Step(AndroidAimAngle(Aim.Yaw - Player->ViewRotation.Yaw), Profile.response, Profile.speed, DeltaTime, AndroidAimStick);
    INT Pitch = AndroidAimPitchMotion.Step(AndroidAimAngle(Aim.Pitch - Player->ViewRotation.Pitch), Profile.response, Profile.speed, DeltaTime, AndroidAimStick);
    Player->ViewRotation.Yaw = (Player->ViewRotation.Yaw + Yaw) & 65535;
    Player->ViewRotation.Pitch = (Player->ViewRotation.Pitch + Pitch) & 65535;
}
#endif
