#include "x_plat_lib_name_core_application.h"

#import <Cocoa/Cocoa.h>

#include "x_plat_lib_name_base/log/logger.h"

void XPlatLibNameCoreApplication::Quit() {
  LOG_INFO() << " request to quit app";
  dispatch_async(dispatch_get_main_queue(), ^{
    LOG_INFO() << " quit app now";
    [NSApp terminate:nil];
  });
}

bool XPlatLibNameCoreApplication::OpenFolder(const std::string& folder_path) {
  NSString *nstr_folder_path = [[NSString alloc] initWithUTF8String:folder_path.c_str()];
  if (!nstr_folder_path) {
    LOG_WARN() << " NSString from std::string failed: " << folder_path;
    return false;
  }
  NSFileManager *file_manager = [NSFileManager defaultManager];
  if (![file_manager fileExistsAtPath:nstr_folder_path isDirectory:NULL]) {
    LOG_WARN() << " folder not exist: " << folder_path;
    return false;
  }
  NSWorkspace *workspace = [NSWorkspace sharedWorkspace];
  BOOL success = [workspace openFile:nstr_folder_path];
  if (!success) {
    LOG_WARN() << " open folder failed:";
    return false;
  }
  return true;
}
