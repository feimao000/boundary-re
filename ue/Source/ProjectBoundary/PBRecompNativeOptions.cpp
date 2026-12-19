// PBRecompNativeOptions.cpp -- native option value chains restored from the shipping binary.
//
// Native evidence (RE/out/native_work/option_chains.tsv -> extract_chains.py):
//   GetFloat = 0x175C640, SetFloat = 0x177D4D0, GetBool = 0x175A470, SetBool = 0x177DAF0,
//   GetEnum  = 0x175C030, SetEnum  = 0x177CFF0 (all are FName-literal compare chains over
//   UProjectBoundaryUserSettings fields; offsets cross-checked against sdk_schema.json).
// Entry points: PBOptions::GetFloatOption (in PBRecompNativeExt2.cpp),
//   GetBoolOption/GetEnumOption/SetBoolOption/SetEnumOption/SetFloatOption (here).
// FName literals: VSync->base bUseVSync@0x28 (port field bVSync), DLSS/FSR/XESS -> TURNDLSS/TURNFSR/TURNXESS,
//   DisplayMode -> base FullscreenMode-ish @0x98 (port field DisplayMode); GetEnum("Resolution") is NOT a
//   field read in the native: it enumerates supported resolutions (0x1433246B0) and returns the index of
//   the current settings resolution (0x80/0x84), 0xff if not found -- port keeps the dumped uint8
//   UProjectBoundaryUserSettings::Resolution field because the base UGameUserSettings layout is not
//   present in this UObject-based port (documented boundary).
#include "CoreMinimal.h"
#include "PBGenerated.h"

DEFINE_LOG_CATEGORY_STATIC(LogPBRecompNativeOptions, Log, All);

// PORT EXTENSION (round35): FName not among the 20 native bool-chain literals (e.g. BP UI's
// "StreamerMode") is stored here so option widgets still have storage; the shipping chain 0x177DAF0
// would simply do nothing for such names. Known chain names always take the real field path.
TMap<FName, bool> GPBRecompExtraBoolOptions;

int32 GPBRecompPBOptionsBoolSetCalls = 0;
int32 GPBRecompPBOptionsEnumSetCalls = 0;
FName GPBRecompLastBoolOptionName;
FName GPBRecompLastEnumOptionName;

// PBOptions::SettingOptionMap lookup, native 0x169CFE0: TMap::Find(name) and value != null.
static bool PBRecompIsValidOption(UPBOptions* Opt, FName Name)
{
	if (!Opt) return false;
	UPBSettingOption* const* Found = Opt->SettingOptionMap.Find(Name);
	return Found != nullptr && *Found != nullptr;
}

// ---- GetFloat / SetFloat (39 fields; native 0x175C640 / 0x177D4D0) ----
float PBRecompGetFloatSetting(UProjectBoundaryUserSettings* S, FName N)
{
	if (!S) return 0.0f;
	if (N == FName(TEXT("MouseSensitivity"))) { return S->MouseSensitivity; }
	if (N == FName(TEXT("MouseHorizontalSensitivity"))) { return S->MouseHorizontalSensitivity; }
	if (N == FName(TEXT("MouseVerticalSensitivity"))) { return S->MouseVerticalSensitivity; }
	if (N == FName(TEXT("MouseSensitivityADS"))) { return S->MouseSensitivityADS; }
	if (N == FName(TEXT("MouseHorizontalSensitivityADS"))) { return S->MouseHorizontalSensitivityADS; }
	if (N == FName(TEXT("MouseVerticalSensitivityADS"))) { return S->MouseVerticalSensitivityADS; }
	if (N == FName(TEXT("GamepadSpeed"))) { return S->GamepadSpeed; }
	if (N == FName(TEXT("GamepadSpeedX"))) { return S->GamepadSpeedX; }
	if (N == FName(TEXT("GamepadSpeedY"))) { return S->GamepadSpeedY; }
	if (N == FName(TEXT("GamepadADSSpeed"))) { return S->GamepadADSSpeed; }
	if (N == FName(TEXT("GamepadADSSpeedX"))) { return S->GamepadADSSpeedX; }
	if (N == FName(TEXT("GamepadADSSpeedY"))) { return S->GamepadADSSpeedY; }
	if (N == FName(TEXT("MotionSpeed"))) { return S->MotionSpeed; }
	if (N == FName(TEXT("MotionSpeedX"))) { return S->MotionSpeedX; }
	if (N == FName(TEXT("MotionSpeedY"))) { return S->MotionSpeedY; }
	if (N == FName(TEXT("MotionADSSpeed"))) { return S->MotionADSSpeed; }
	if (N == FName(TEXT("MotionADSSpeedX"))) { return S->MotionADSSpeedX; }
	if (N == FName(TEXT("MotionADSSpeedY"))) { return S->MotionADSSpeedY; }
	if (N == FName(TEXT("LeftDeadZone"))) { return S->LeftDeadZone; }
	if (N == FName(TEXT("RightDeadZone"))) { return S->RightDeadZone; }
	if (N == FName(TEXT("MainVolumn"))) { return S->MainVolumn; }
	if (N == FName(TEXT("MusicVolumn"))) { return S->MusicVolumn; }
	if (N == FName(TEXT("ConversationVolumn"))) { return S->ConversationVolumn; }
	if (N == FName(TEXT("EffectVolumn"))) { return S->EffectVolumn; }
	if (N == FName(TEXT("VoiceChatVolume"))) { return S->VoiceChatVolume; }
	if (N == FName(TEXT("Brightness"))) { return S->Brightness; }
	if (N == FName(TEXT("FOV"))) { return S->FOV; }
	if (N == FName(TEXT("IMAGEENHANCE"))) { return S->IMAGEENHANCE; }
	if (N == FName(TEXT("GunFunnel_Red"))) { return S->GunFunnel_Red; }
	if (N == FName(TEXT("GunFunnel_Green"))) { return S->GunFunnel_Green; }
	if (N == FName(TEXT("GunFunnel_Blue"))) { return S->GunFunnel_Blue; }
	if (N == FName(TEXT("GunFunnel_LineWidth"))) { return S->GunFunnel_LineWidth; }
	if (N == FName(TEXT("GunFunnel_Length"))) { return S->GunFunnel_Length; }
	if (N == FName(TEXT("HotLine_Red"))) { return S->HotLine_Red; }
	if (N == FName(TEXT("HotLine_Green"))) { return S->HotLine_Green; }
	if (N == FName(TEXT("HotLine_Blue"))) { return S->HotLine_Blue; }
	if (N == FName(TEXT("HotLine_Length"))) { return S->HotLine_Length; }
	if (N == FName(TEXT("HotLine_LineWidth"))) { return S->HotLine_LineWidth; }
	if (N == FName(TEXT("HDRBrightness"))) { return S->HDRBrightness; }
	return 0.0f;
}

void PBRecompSetFloatSetting(UProjectBoundaryUserSettings* S, FName N, float V)
{
	if (!S) return;
	if (N == FName(TEXT("MouseSensitivity"))) { S->MouseSensitivity = V; return; }
	if (N == FName(TEXT("MouseHorizontalSensitivity"))) { S->MouseHorizontalSensitivity = V; return; }
	if (N == FName(TEXT("MouseVerticalSensitivity"))) { S->MouseVerticalSensitivity = V; return; }
	if (N == FName(TEXT("MouseSensitivityADS"))) { S->MouseSensitivityADS = V; return; }
	if (N == FName(TEXT("MouseHorizontalSensitivityADS"))) { S->MouseHorizontalSensitivityADS = V; return; }
	if (N == FName(TEXT("MouseVerticalSensitivityADS"))) { S->MouseVerticalSensitivityADS = V; return; }
	if (N == FName(TEXT("GamepadSpeed"))) { S->GamepadSpeed = V; return; }
	if (N == FName(TEXT("GamepadSpeedX"))) { S->GamepadSpeedX = V; return; }
	if (N == FName(TEXT("GamepadSpeedY"))) { S->GamepadSpeedY = V; return; }
	if (N == FName(TEXT("GamepadADSSpeed"))) { S->GamepadADSSpeed = V; return; }
	if (N == FName(TEXT("GamepadADSSpeedX"))) { S->GamepadADSSpeedX = V; return; }
	if (N == FName(TEXT("GamepadADSSpeedY"))) { S->GamepadADSSpeedY = V; return; }
	if (N == FName(TEXT("MotionSpeed"))) { S->MotionSpeed = V; return; }
	if (N == FName(TEXT("MotionSpeedX"))) { S->MotionSpeedX = V; return; }
	if (N == FName(TEXT("MotionSpeedY"))) { S->MotionSpeedY = V; return; }
	if (N == FName(TEXT("MotionADSSpeed"))) { S->MotionADSSpeed = V; return; }
	if (N == FName(TEXT("MotionADSSpeedX"))) { S->MotionADSSpeedX = V; return; }
	if (N == FName(TEXT("MotionADSSpeedY"))) { S->MotionADSSpeedY = V; return; }
	if (N == FName(TEXT("LeftDeadZone"))) { S->LeftDeadZone = V; return; }
	if (N == FName(TEXT("RightDeadZone"))) { S->RightDeadZone = V; return; }
	if (N == FName(TEXT("MainVolumn"))) { S->MainVolumn = V; return; }
	if (N == FName(TEXT("MusicVolumn"))) { S->MusicVolumn = V; return; }
	if (N == FName(TEXT("ConversationVolumn"))) { S->ConversationVolumn = V; return; }
	if (N == FName(TEXT("EffectVolumn"))) { S->EffectVolumn = V; return; }
	if (N == FName(TEXT("VoiceChatVolume"))) { S->VoiceChatVolume = V; return; }
	if (N == FName(TEXT("Brightness"))) { S->Brightness = V; return; }
	if (N == FName(TEXT("FOV"))) { S->FOV = V; return; }
	if (N == FName(TEXT("IMAGEENHANCE"))) { S->IMAGEENHANCE = V; return; }
	if (N == FName(TEXT("GunFunnel_Red"))) { S->GunFunnel_Red = V; return; }
	if (N == FName(TEXT("GunFunnel_Green"))) { S->GunFunnel_Green = V; return; }
	if (N == FName(TEXT("GunFunnel_Blue"))) { S->GunFunnel_Blue = V; return; }
	if (N == FName(TEXT("GunFunnel_Length"))) { S->GunFunnel_Length = V; return; }
	if (N == FName(TEXT("HotLine_Red"))) { S->HotLine_Red = V; return; }
	if (N == FName(TEXT("HotLine_Green"))) { S->HotLine_Green = V; return; }
	if (N == FName(TEXT("HotLine_Blue"))) { S->HotLine_Blue = V; return; }
	if (N == FName(TEXT("HotLine_Length"))) { S->HotLine_Length = V; return; }
	if (N == FName(TEXT("HotLine_LineWidth"))) { S->HotLine_LineWidth = V; return; }
	if (N == FName(TEXT("GunFunnel_LineWidth"))) { S->GunFunnel_LineWidth = V; return; }
	if (N == FName(TEXT("HDRBrightness"))) { S->HDRBrightness = V; return; }
}

// ---- GetBool / SetBool (20 fields; native 0x175A470 / 0x177DAF0) ----
bool PBRecompGetBoolSetting(UProjectBoundaryUserSettings* S, FName N)
{
	if (!S) return false;
	if (N == FName(TEXT("InvertY"))) { return S->InvertY != 0; }
	if (N == FName(TEXT("GamepadInvertY"))) { return S->GamepadInvertY != 0; }
	if (N == FName(TEXT("MotionInvertY"))) { return S->MotionInvertY != 0; }
	if (N == FName(TEXT("EnableMotion"))) { return S->EnableMotion != 0; }
	if (N == FName(TEXT("EnableAutoAiming"))) { return S->EnableAutoAiming != 0; }
	if (N == FName(TEXT("Vibration"))) { return S->Vibration != 0; }
	if (N == FName(TEXT("Mic"))) { return S->Mic != 0; }
	if (N == FName(TEXT("VSync"))) { return S->bVSync != 0; }
	if (N == FName(TEXT("DepthOfField"))) { return S->DepthofField != 0; }
	if (N == FName(TEXT("MotionBlur"))) { return S->MotionBlur != 0; }
	if (N == FName(TEXT("GunFunnel"))) { return S->GunFunnel != 0; }
	if (N == FName(TEXT("Hotline"))) { return S->Hotline != 0; }
	if (N == FName(TEXT("RayTracing"))) { return S->RayTracing != 0; }
	if (N == FName(TEXT("DLSS"))) { return S->TURNDLSS != 0; }
	if (N == FName(TEXT("FSR"))) { return S->TURNFSR != 0; }
	if (N == FName(TEXT("XESS"))) { return S->TURNXESS != 0; }
	if (N == FName(TEXT("TextChat"))) { return S->TextChat != 0; }
	if (N == FName(TEXT("TextChatFilter"))) { return S->TextChatFilter != 0; }
	if (N == FName(TEXT("CustomPlayerName"))) { return S->CustomPlayerName != 0; }
	if (N == FName(TEXT("DisableChatRoom"))) { return S->DisableChatRoom != 0; }
	if (const bool* P = GPBRecompExtraBoolOptions.Find(N)) { return *P; }
	return false;
}

void PBRecompSetBoolSetting(UProjectBoundaryUserSettings* S, FName N, bool V)
{
	if (!S) return;
	if (N == FName(TEXT("InvertY"))) { S->InvertY = V; return; }
	if (N == FName(TEXT("GamepadInvertY"))) { S->GamepadInvertY = V; return; }
	if (N == FName(TEXT("MotionInvertY"))) { S->MotionInvertY = V; return; }
	if (N == FName(TEXT("EnableMotion"))) { S->EnableMotion = V; return; }
	if (N == FName(TEXT("EnableAutoAiming"))) { S->EnableAutoAiming = V; return; }
	if (N == FName(TEXT("Vibration"))) { S->Vibration = V; return; }
	if (N == FName(TEXT("Mic"))) { S->Mic = V; return; }
	if (N == FName(TEXT("VSync"))) { S->bVSync = V; return; }
	if (N == FName(TEXT("GunFunnel"))) { S->GunFunnel = V; return; }
	if (N == FName(TEXT("Hotline"))) { S->Hotline = V; return; }
	if (N == FName(TEXT("TextChat"))) { S->TextChat = V; return; }
	if (N == FName(TEXT("TextChatFilter"))) { S->TextChatFilter = V; return; }
	if (N == FName(TEXT("CustomPlayerName"))) { S->CustomPlayerName = V; return; }
	if (N == FName(TEXT("DisableChatRoom"))) { S->DisableChatRoom = V; return; }
	if (N == FName(TEXT("DepthOfField"))) { S->DepthofField = V; return; }
	if (N == FName(TEXT("MotionBlur"))) { S->MotionBlur = V; return; }
	if (N == FName(TEXT("RayTracing"))) { S->RayTracing = V; return; }
	if (N == FName(TEXT("DLSS"))) { S->TURNDLSS = V; return; }
	if (N == FName(TEXT("FSR"))) { S->TURNFSR = V; return; }
	if (N == FName(TEXT("XESS"))) { S->TURNXESS = V; return; }
	GPBRecompExtraBoolOptions.Add(N, V);   // PORT EXTENSION: unmapped FName fallback (see top)
}

// ---- GetEnum / SetEnum (29 / 27 fields; native 0x175C030 / 0x177CFF0) ----
uint8 PBRecompGetEnumSetting(UProjectBoundaryUserSettings* S, FName N)
{
	if (!S) return 0;
	if (N == FName(TEXT("AvaliableGamepad"))) { return S->AvaliableGamepad; }
	if (N == FName(TEXT("AimMethod_Keyboard"))) { return S->AimMethod_Keyboard; }
	if (N == FName(TEXT("AimMethod_Gamepad"))) { return S->AimMethod_Gamepad; }
	if (N == FName(TEXT("BoostSprintMethod"))) { return S->BoostSprintMethod; }
	if (N == FName(TEXT("BrakingMethod"))) { return S->BrakingMethod; }
	if (N == FName(TEXT("AutoCatchSurface"))) { return S->AutoCatchSurface; }
	if (N == FName(TEXT("StickLayout"))) { return S->StickLayout; }
	if (N == FName(TEXT("ManuallyClimbInput"))) { return S->ManuallyClimbInput; }
	if (N == FName(TEXT("ManuallyDetachInput"))) { return S->ManuallyDetachInput; }
	if (N == FName(TEXT("VoiceLanguage"))) { return S->VoiceLanguage; }
	if (N == FName(TEXT("DisplayMode"))) { return S->DisplayMode; }
	if (N == FName(TEXT("MarkMethod"))) { return S->MarkMethod; }
	if (N == FName(TEXT("ScoreboardMethod"))) { return S->ScoreboardMethod; }
	if (N == FName(TEXT("AntiAliasing"))) { return S->AntiAliasing; }
	if (N == FName(TEXT("ShadowQuality"))) { return S->ShadowQuality; }
	if (N == FName(TEXT("TextureQuality"))) { return S->TextureQuality; }
	if (N == FName(TEXT("FrameRate"))) { return S->FrameRate; }
	if (N == FName(TEXT("ColorDeficiency"))) { return S->ColorDeficiency; }
	if (N == FName(TEXT("DLSSQuality"))) { return S->DLSSQuality; }
	if (N == FName(TEXT("FSRQuality"))) { return S->FSRQuality; }
	if (N == FName(TEXT("XESSQuality"))) { return S->XESSQuality; }
	if (N == FName(TEXT("ManualClimbMethod"))) { return S->ManualClimbMethod; }
	if (N == FName(TEXT("SuperResolution"))) { return S->SuperResolution; }
	if (N == FName(TEXT("SuperResolutionQuality"))) { return S->SuperResolutionQuality; }
	if (N == FName(TEXT("VoiceChatRecordMode"))) { return S->VoiceChatRecordMode; }
	if (N == FName(TEXT("Language"))) { return S->Language; }
	if (N == FName(TEXT("GraphicsQuality"))) { return S->GraphicsQuality; }
	if (N == FName(TEXT("PostprocessingQuality"))) { return S->PostprocessingQuality; }
	return 0;
}

void PBRecompSetEnumSetting(UProjectBoundaryUserSettings* S, FName N, uint8 V)
{
	if (!S) return;
	if (N == FName(TEXT("AvaliableGamepad"))) { S->AvaliableGamepad = V; return; }
	if (N == FName(TEXT("AimMethod_Keyboard"))) { S->AimMethod_Keyboard = V; return; }
	if (N == FName(TEXT("AimMethod_Gamepad"))) { S->AimMethod_Gamepad = V; return; }
	if (N == FName(TEXT("BoostSprintMethod"))) { S->BoostSprintMethod = V; return; }
	if (N == FName(TEXT("BrakingMethod"))) { S->BrakingMethod = V; return; }
	if (N == FName(TEXT("AutoCatchSurface"))) { S->AutoCatchSurface = V; return; }
	if (N == FName(TEXT("StickLayout"))) { S->StickLayout = V; return; }
	if (N == FName(TEXT("ManuallyClimbInput"))) { S->ManuallyClimbInput = V; return; }
	if (N == FName(TEXT("ManuallyDetachInput"))) { S->ManuallyDetachInput = V; return; }
	if (N == FName(TEXT("VoiceLanguage"))) { S->VoiceLanguage = V; return; }
	if (N == FName(TEXT("DisplayMode"))) { S->DisplayMode = V; return; }
	if (N == FName(TEXT("MarkMethod"))) { S->MarkMethod = V; return; }
	if (N == FName(TEXT("ScoreboardMethod"))) { S->ScoreboardMethod = V; return; }
	if (N == FName(TEXT("FrameRate"))) { S->FrameRate = V; return; }
	if (N == FName(TEXT("ColorDeficiency"))) { S->ColorDeficiency = V; return; }
	if (N == FName(TEXT("ManualClimbMethod"))) { S->ManualClimbMethod = V; return; }
	if (N == FName(TEXT("VoiceChatRecordMode"))) { S->VoiceChatRecordMode = V; return; }
	if (N == FName(TEXT("Language"))) { S->Language = V; return; }
	if (N == FName(TEXT("AntiAliasing"))) { S->AntiAliasing = V; return; }
	if (N == FName(TEXT("ShadowQuality"))) { S->ShadowQuality = V; return; }
	if (N == FName(TEXT("TextureQuality"))) { S->TextureQuality = V; return; }
	if (N == FName(TEXT("PostprocessingQuality"))) { S->PostprocessingQuality = V; return; }
	if (N == FName(TEXT("DLSSQuality"))) { S->DLSSQuality = V; return; }
	if (N == FName(TEXT("FSRQuality"))) { S->FSRQuality = V; return; }
	if (N == FName(TEXT("XESSQuality"))) { S->XESSQuality = V; return; }
	if (N == FName(TEXT("SuperResolution"))) { S->SuperResolution = V; return; }
	if (N == FName(TEXT("SuperResolutionQuality"))) { S->SuperResolutionQuality = V; return; }
}


// ---- PBOptions::GetBoolOption / GetEnumOption (native 0x16969A0 / 0x1697630 -> jmp settings chain) ----
bool UPBOptions::GetBoolOption(FName OptionName)
{
	// thunk 0x1833ED0 -> 0x16969A0: `rcx=[rcx+0x270]; if (!settings) return false; jmp 0x175A470`.
	return PBRecompGetBoolSetting(PBGameUserSettings, OptionName);
}

uint8 UPBOptions::GetEnumOption(FName OptionName)
{
	// thunk 0x18341B0 -> 0x1697630: settings null -> 0; else jmp 0x175C030.
	if (PBGameUserSettings && OptionName == FName(TEXT("Resolution")))
	{
		// native 0x175C030 special case: enumerate supported resolutions (0x1433246B0) and return the
		// index matching the settings resolution; 0xff if none. Port boundary: base UGameUserSettings
		// resolution fields are absent -> use the dumped option field.
		return PBGameUserSettings->Resolution;
	}
	return PBRecompGetEnumSetting(PBGameUserSettings, OptionName);
}

// ---- PBOptions::SetFloatOption (native 0x16B2590; thunk 0x18358D0) ----
void UPBOptions::SetFloatOption(FName OptionName, float Value)
{
	// smoke-visible call records kept from the round-4 placeholder (SetCameraSensitivityUp asserts +1).
	++GPBRecompPBOptionsFloatSetCalls;
	GPBRecompLastFloatOptionName = OptionName;
	GPBRecompLastFloatOptionValue = Value;
	// native body: if (!PBGameUserSettings) return; if (!IsValidOption(this,name)) return;
	//   old = settings->GetFloat(name); old==Value ? PendingSaveOptions.Remove(name) : Add(name);
	//   settings->SetFloat(name,Value); clear undumped TMap@0x200 entry.
	if (!PBGameUserSettings || !PBRecompIsValidOption(this, OptionName))
	{
		return;
	}
	const float Old = PBRecompGetFloatSetting(PBGameUserSettings, OptionName);
	if (Old == Value)
	{
		PendingSaveOptions.Remove(OptionName);
	}
	else
	{
		PendingSaveOptions.Add(OptionName);
	}
	PBRecompSetFloatSetting(PBGameUserSettings, OptionName, Value);
	// native then clears a value in an undumped TMap<FName,...> at this+0x200 (no schema field, not modelled).
}

// ---- PBOptions::SetBoolOption (native 0x16B2330) / SetEnumOption (native 0x16B24A0) ----
void UPBOptions::SetBoolOption(FName OptionName, bool Value)
{
	++GPBRecompPBOptionsBoolSetCalls;
	GPBRecompLastBoolOptionName = OptionName;
	if (!PBGameUserSettings || !PBRecompIsValidOption(this, OptionName)) return;
	const bool Old = PBRecompGetBoolSetting(PBGameUserSettings, OptionName);
	if (Old == Value) PendingSaveOptions.Remove(OptionName); else PendingSaveOptions.Add(OptionName);
	PBRecompSetBoolSetting(PBGameUserSettings, OptionName, Value);
}

void UPBOptions::SetEnumOption(FName OptionName, uint8 Value)
{
	++GPBRecompPBOptionsEnumSetCalls;
	GPBRecompLastEnumOptionName = OptionName;
	if (!PBGameUserSettings || !PBRecompIsValidOption(this, OptionName)) return;
	const uint8 Old = PBRecompGetEnumSetting(PBGameUserSettings, OptionName);
	if (Old == Value) PendingSaveOptions.Remove(OptionName); else PendingSaveOptions.Add(OptionName);
	PBRecompSetEnumSetting(PBGameUserSettings, OptionName, Value);
}

