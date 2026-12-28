
#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

NSBundle * _Nullable DTokBundle(void);

NSString *DTokLocalizedString(NSString *key);

#define IKLocalize(key) DTokLocalizedString(key)

NS_ASSUME_NONNULL_END
