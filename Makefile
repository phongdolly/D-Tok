TARGET := iphone:clang:16.5
INSTALL_TARGET_PROCESSES = TikTok
include $(THEOS)/makefiles/common.mk

TWEAK_NAME = DTok

# Keeps the version shown in Settings in sync with control automatically, instead of a second
# hardcoded copy that could drift out of sync with the .deb's actual version.
DTOK_VERSION := $(shell awk -F': ' '/^Version:/{print $$2}' control)

DTok_FILES = Tweak.x clean_identity/identity.x clean_identity/CleanIdentityPrefs.m $(wildcard *.m JGProgressHUD/*.m Settings/*.m)
DTok_FRAMEWORKS = UIKit Foundation CoreGraphics Photos ImageIO CoreServices SystemConfiguration SafariServices Security QuartzCore
DTok_CFLAGS = -fobjc-arc -Wno-unused-variable -Wno-unused-value -Wno-deprecated-declarations -Wno-nullability-completeness -Wno-unused-function -Wno-incompatible-pointer-types -Wno-arc-performSelector-leaks -DDTOK_VERSION_STRING='"$(DTOK_VERSION)"'

include $(THEOS)/makefiles/tweak.mk

after-stage::
	@echo "Staged DTok.dylib + layout/Library/Application Support/DTok.bundle"
