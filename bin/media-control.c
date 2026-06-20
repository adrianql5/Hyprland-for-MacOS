#include <CoreFoundation/CoreFoundation.h>
#include <CoreAudio/CoreAudio.h>
#include <AudioToolbox/AudioServices.h>
#include <dlfcn.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

typedef void (*MRMediaRemoteSendCommandFn)(int command, CFDictionaryRef options);

static int audio_error(const char *action, OSStatus status)
{
    fprintf(stderr, "%s failed: %d\n", action, (int)status);
    return 70;
}

static int command_for_name(const char *name)
{
    if (!strcmp(name, "playpause") || !strcmp(name, "toggle")) return 2;
    if (!strcmp(name, "play")) return 0;
    if (!strcmp(name, "pause")) return 1;
    if (!strcmp(name, "stop")) return 3;
    if (!strcmp(name, "next")) return 4;
    if (!strcmp(name, "previous") || !strcmp(name, "prev")) return 5;

    return -1;
}

static void usage(const char *program)
{
    fprintf(stderr, "Usage: %s check|playpause|play|pause|stop|next|previous|volume-up|volume-down|volume-get|mute\n", program);
}

static OSStatus read_default_device(AudioObjectPropertySelector selector, AudioDeviceID *device)
{
    UInt32 size = sizeof(*device);
    AudioObjectPropertyAddress address = {
        selector,
        kAudioObjectPropertyScopeGlobal,
        kAudioObjectPropertyElementMain
    };

    return AudioObjectGetPropertyData(
        kAudioObjectSystemObject,
        &address,
        0,
        NULL,
        &size,
        device
    );
}

static int get_default_output_device(AudioDeviceID *device)
{
    OSStatus status = read_default_device(kAudioHardwarePropertyDefaultOutputDevice, device);
    if (status == noErr && *device != kAudioObjectUnknown) return 0;

    status = read_default_device(kAudioHardwarePropertyDefaultSystemOutputDevice, device);
    if (status == noErr && *device != kAudioObjectUnknown) return 0;

    if (status != noErr) return audio_error("get default output device", status);
    fprintf(stderr, "No default output device\n");
    return 70;
}

static AudioObjectPropertyAddress volume_address(void)
{
    AudioObjectPropertyAddress address = {
        kAudioHardwareServiceDeviceProperty_VirtualMainVolume,
        kAudioDevicePropertyScopeOutput,
        kAudioObjectPropertyElementMain
    };

    return address;
}

static AudioObjectPropertyAddress mute_address(void)
{
    AudioObjectPropertyAddress address = {
        kAudioDevicePropertyMute,
        kAudioDevicePropertyScopeOutput,
        kAudioObjectPropertyElementMain
    };

    return address;
}

static Float32 clamp_volume(Float32 volume)
{
    if (volume < 0.0f) return 0.0f;
    if (volume > 1.0f) return 1.0f;
    return volume;
}

static int get_output_volume(AudioDeviceID device, Float32 *volume)
{
    UInt32 size = sizeof(*volume);
    AudioObjectPropertyAddress address = volume_address();
    OSStatus status = AudioObjectGetPropertyData(
        device,
        &address,
        0,
        NULL,
        &size,
        volume
    );

    if (status != noErr) return audio_error("get output volume", status);
    return 0;
}

static int set_output_volume(AudioDeviceID device, Float32 volume)
{
    volume = clamp_volume(volume);

    UInt32 size = sizeof(volume);
    AudioObjectPropertyAddress address = volume_address();
    OSStatus status = AudioObjectSetPropertyData(
        device,
        &address,
        0,
        NULL,
        size,
        &volume
    );

    if (status != noErr) return audio_error("set output volume", status);
    return 0;
}

static int set_output_mute(AudioDeviceID device, UInt32 mute)
{
    UInt32 size = sizeof(mute);
    AudioObjectPropertyAddress address = mute_address();
    OSStatus status = AudioObjectSetPropertyData(
        device,
        &address,
        0,
        NULL,
        size,
        &mute
    );

    if (status != noErr) return audio_error("set output mute", status);
    return 0;
}

static int adjust_output_volume(Float32 delta)
{
    AudioDeviceID device = kAudioObjectUnknown;
    Float32 volume = 0.0f;
    int result = get_default_output_device(&device);
    if (result) return result;

    result = get_output_volume(device, &volume);
    if (result) return result;

    if (delta > 0.0f) {
        set_output_mute(device, 0);
    }

    return set_output_volume(device, volume + delta);
}

static int print_output_volume(void)
{
    AudioDeviceID device = kAudioObjectUnknown;
    Float32 volume = 0.0f;
    int result = get_default_output_device(&device);
    if (result) return result;

    result = get_output_volume(device, &volume);
    if (result) return result;

    printf("%.0f\n", (double)(volume * 100.0f));
    return 0;
}

static int toggle_output_mute(void)
{
    AudioDeviceID device = kAudioObjectUnknown;
    UInt32 muted = 0;
    UInt32 size = sizeof(muted);
    int result = get_default_output_device(&device);
    if (result) return result;

    AudioObjectPropertyAddress address = mute_address();
    OSStatus status = AudioObjectGetPropertyData(
        device,
        &address,
        0,
        NULL,
        &size,
        &muted
    );

    if (status != noErr) return audio_error("get output mute", status);
    return set_output_mute(device, muted ? 0 : 1);
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        usage(argv[0]);
        return 64;
    }

    if (!strcmp(argv[1], "volume-up")) return adjust_output_volume(0.05f);
    if (!strcmp(argv[1], "volume-down")) return adjust_output_volume(-0.05f);
    if (!strcmp(argv[1], "volume-get")) return print_output_volume();
    if (!strcmp(argv[1], "mute")) return toggle_output_mute();

    void *media_remote = dlopen(
        "/System/Library/PrivateFrameworks/MediaRemote.framework/MediaRemote",
        RTLD_LAZY
    );

    if (!media_remote) {
        media_remote = dlopen(
            "/System/Library/PrivateFrameworks/MediaRemote.framework/Versions/A/MediaRemote",
            RTLD_LAZY
        );
    }

    if (!media_remote) {
        fprintf(stderr, "Could not load MediaRemote.framework: %s\n", dlerror());
        return 69;
    }

    MRMediaRemoteSendCommandFn send_command =
        (MRMediaRemoteSendCommandFn)dlsym(media_remote, "MRMediaRemoteSendCommand");

    if (!send_command) {
        fprintf(stderr, "Could not load MRMediaRemoteSendCommand: %s\n", dlerror());
        dlclose(media_remote);
        return 69;
    }

    if (!strcmp(argv[1], "check")) {
        dlclose(media_remote);
        return 0;
    }

    int command = command_for_name(argv[1]);
    if (command < 0) {
        usage(argv[0]);
        dlclose(media_remote);
        return 64;
    }

    send_command(command, NULL);
    CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.15, false);

    dlclose(media_remote);
    return 0;
}
