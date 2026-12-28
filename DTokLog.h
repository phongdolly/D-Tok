#ifndef DTOK_LOG_H
#define DTOK_LOG_H

#import <Foundation/Foundation.h>
#import <os/log.h>

static inline os_log_t DTokLogHandle(void) {
    static os_log_t handle;
    static dispatch_once_t once;
    dispatch_once(&once, ^{
        handle = os_log_create("com.phongdolly.dtok", "tweak");
    });
    return handle;
}

static inline BOOL DTokDebugLoggingEnabled(void) {
    return [[NSUserDefaults standardUserDefaults] boolForKey:@"debug_logging"];
}

static inline NSString *DTokDebugLogFilePath(void) {
    return [NSTemporaryDirectory() stringByAppendingPathComponent:@"dtok_debug.log"];
}

static inline void DTokWriteDebugLogFile(NSString *message) {
    @try {
        NSString *logPath = DTokDebugLogFilePath();
        NSString *timestamp = [[NSDate date] description];
        NSString *logMessage = [NSString stringWithFormat:@"[%@] %@\n", timestamp, message];
        NSData *logData = [logMessage dataUsingEncoding:NSUTF8StringEncoding];
        if (!logData) return;

        if ([[NSFileManager defaultManager] fileExistsAtPath:logPath]) {
            NSFileHandle *fileHandle = [NSFileHandle fileHandleForWritingAtPath:logPath];
            [fileHandle seekToEndOfFile];
            [fileHandle writeData:logData];
            [fileHandle closeFile];
        } else {
            [logMessage writeToFile:logPath atomically:YES encoding:NSUTF8StringEncoding error:nil];
        }
    } @catch (__unused NSException *exception) {

    }
}

#define ITLog(tag, fmt, ...) \
    do { \
        NSString *_itMsg = [NSString stringWithFormat:(fmt), ##__VA_ARGS__]; \
        os_log(DTokLogHandle(), "DTOK [" tag "] %{public}s", [_itMsg UTF8String]); \
        DTokWriteDebugLogFile([NSString stringWithFormat:@"[%s] %@", tag, _itMsg]); \
    } while (0)

#define ITError(tag, fmt, ...) \
    do { \
        NSString *_itMsg = [NSString stringWithFormat:(fmt), ##__VA_ARGS__]; \
        os_log_error(DTokLogHandle(), "DTOK [" tag "] ERROR: %{public}s", [_itMsg UTF8String]); \
        DTokWriteDebugLogFile([NSString stringWithFormat:@"[%s] ERROR: %@", tag, _itMsg]); \
    } while (0)

#define ITDebug(tag, fmt, ...) \
    do { if (DTokDebugLoggingEnabled()) ITLog(tag, fmt, ##__VA_ARGS__); } while (0)

#endif
