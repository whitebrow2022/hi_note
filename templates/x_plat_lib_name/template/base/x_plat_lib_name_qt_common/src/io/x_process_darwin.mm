#include "x_process_p.h"

// 
#import <Foundation/Foundation.h>

BEGIN_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON

QProcessEnvironment QProcessEnvironment::systemEnvironment()
{
    __block QProcessEnvironment env;
    [[[NSProcessInfo processInfo] environment]
        enumerateKeysAndObjectsUsingBlock:^(NSString *name, NSString *value, BOOL *__unused stop) {
        env.d->vars.insert(
            QProcessEnvironmentPrivate::Key(QString::fromNSString(name).toLocal8Bit()),
            QProcessEnvironmentPrivate::Value(QString::fromNSString(value).toLocal8Bit()));
    }];
    return env;
}

END_NAMESPACE_X_PLAT_LIB_NAME_QT_COMMON
