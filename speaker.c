/* The default macOS output device as a blocking PCM writer. Audio Queue Services calls back on
 * its own thread when a buffer is free, so a semaphore is all the caller ever waits on. */
#include <AudioToolbox/AudioToolbox.h>
#include <dispatch/dispatch.h>
#include <stdint.h>
#include <string.h>

enum { BUFFERS = 3 };

static AudioQueueRef queue;
static AudioQueueBufferRef buffers[BUFFERS];
static dispatch_semaphore_t free_buffers;
static size_t capacity;
static int next_buffer;

static void played(void *user, AudioQueueRef q, AudioQueueBufferRef b) {
    (void)user; (void)q; (void)b;
    dispatch_semaphore_signal(free_buffers);
}

/* Opens mono 16-bit output taking up to `frames` samples per write. Returns 0 or an OSStatus. */
int32_t murmur_open(uint32_t rate, uint32_t frames) {
    AudioStreamBasicDescription format = {
        .mSampleRate = rate, .mFormatID = kAudioFormatLinearPCM,
        .mFormatFlags = kLinearPCMFormatFlagIsSignedInteger | kLinearPCMFormatFlagIsPacked,
        .mBytesPerPacket = 2, .mFramesPerPacket = 1, .mBytesPerFrame = 2,
        .mChannelsPerFrame = 1, .mBitsPerChannel = 16,
    };
    OSStatus status = AudioQueueNewOutput(&format, played, NULL, NULL, NULL, 0, &queue);
    if (status) return status;
    capacity = frames;
    free_buffers = dispatch_semaphore_create(0);
    for (int i = 0; i < BUFFERS; i++) {
        if ((status = AudioQueueAllocateBuffer(queue, frames * 2, &buffers[i]))) return status;
        dispatch_semaphore_signal(free_buffers);
    }
    return AudioQueueStart(queue, NULL);
}

/* Queues one chunk, waiting for a free buffer. Gives up after two seconds without a sound card. */
int32_t murmur_write(const int16_t *samples, size_t count) {
    if (count > capacity) return kAudio_ParamError;
    if (dispatch_semaphore_wait(free_buffers, dispatch_time(DISPATCH_TIME_NOW, 2 * NSEC_PER_SEC))) return -1;
    AudioQueueBufferRef buffer = buffers[next_buffer];
    next_buffer = (next_buffer + 1) % BUFFERS;
    memcpy(buffer->mAudioData, samples, count * 2);
    buffer->mAudioDataByteSize = (UInt32)(count * 2);
    return AudioQueueEnqueueBuffer(queue, buffer, 0, NULL);
}

/* Plays what is queued, then closes the device. */
void murmur_close(void) {
    for (int i = 0; i < BUFFERS; i++) {
        dispatch_semaphore_wait(free_buffers, dispatch_time(DISPATCH_TIME_NOW, 2 * NSEC_PER_SEC));
    }
    AudioQueueStop(queue, true);
    AudioQueueDispose(queue, true);
}
