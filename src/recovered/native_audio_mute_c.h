#pragma once

static int GhidraAudioMuted = 0;

void GhidraSetAudioMuted(int muted)
{
    GhidraAudioMuted = muted != 0;
}

static BOOL WINAPI GhidraSndPlaySoundA(LPCSTR sound, UINT flags)
{
    if (GhidraAudioMuted) return FALSE;
    return sndPlaySoundA(sound, flags);
}

static MCIERROR WINAPI GhidraMciSendCommandA(
    MCIDEVICEID device, UINT message, DWORD_PTR flags, DWORD_PTR parameters)
{
    if (GhidraAudioMuted) return 0;
    return mciSendCommandA(device, message, flags, parameters);
}

static int __cdecl GhidraCDAudioInitialize(void)
{
    if (GhidraAudioMuted) return 0;
    return CDAudioInitialize();
}

static int __cdecl GhidraCDAudioGetNumDrives(void)
{
    if (GhidraAudioMuted) return 0;
    return CDAudioGetNumDrives();
}

static int __cdecl GhidraCDAudioOpen(int drive)
{
    if (GhidraAudioMuted) return -1;
    return CDAudioOpen(drive);
}

static int __cdecl GhidraCDAudioTerminate(void)
{
    if (GhidraAudioMuted) return 0;
    return CDAudioTerminate();
}

static int __cdecl GhidraCDAudioGetDriveLetter(int device)
{
    if (GhidraAudioMuted) return 0;
    return CDAudioGetDriveLetter(device);
}

static int __cdecl GhidraCDAudioPlayTrack(int device, int track, int parameter)
{
    if (GhidraAudioMuted) return 0;
    return CDAudioPlayTrack(device, track, parameter);
}

static int __cdecl GhidraCDAudioStop(int device, int parameter)
{
    if (GhidraAudioMuted) return 0;
    return CDAudioStop(device, parameter);
}

static int __cdecl GhidraCDAudioPause(int device)
{
    if (GhidraAudioMuted) return 0;
    return CDAudioPause(device);
}

static int __cdecl GhidraCDAudioResume(int device)
{
    if (GhidraAudioMuted) return 0;
    return CDAudioResume(device);
}

static int __cdecl GhidraCDAudioIsPlaying(int device)
{
    if (GhidraAudioMuted) return 0;
    return CDAudioIsPlaying(device);
}

static int __cdecl GhidraCDAudioGetPlayingPos(
    int device, int minutes, int seconds, int frames, int extra)
{
    if (GhidraAudioMuted) return 0;
    return CDAudioGetPlayingPos(device, minutes, seconds, frames, extra);
}

static int __cdecl GhidraCDAudioGetNumTracks(int device)
{
    if (GhidraAudioMuted) return 0;
    return CDAudioGetNumTracks(device);
}

#define sndPlaySoundA GhidraSndPlaySoundA
#define mciSendCommandA GhidraMciSendCommandA
#define CDAudioInitialize GhidraCDAudioInitialize
#define CDAudioGetNumDrives GhidraCDAudioGetNumDrives
#define CDAudioOpen GhidraCDAudioOpen
#define CDAudioTerminate GhidraCDAudioTerminate
#define CDAudioGetDriveLetter GhidraCDAudioGetDriveLetter
#define CDAudioPlayTrack GhidraCDAudioPlayTrack
#define CDAudioStop GhidraCDAudioStop
#define CDAudioPause GhidraCDAudioPause
#define CDAudioResume GhidraCDAudioResume
#define CDAudioIsPlaying GhidraCDAudioIsPlaying
#define CDAudioGetPlayingPos GhidraCDAudioGetPlayingPos
#define CDAudioGetNumTracks GhidraCDAudioGetNumTracks
