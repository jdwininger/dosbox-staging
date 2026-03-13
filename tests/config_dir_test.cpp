#include "gtest/gtest.h"

#include "cross.h"      // for InitConfigDir/GetConfigDir
#include "dosbox.h"     // for DOSBOX_Init and control
#include "control.h"    // for Config

// Verify that DOSBOX_Init no longer requires the caller to invoke
// InitConfigDir beforehand. Previously a missing call triggered an
// assertion in GetConfigDir() when a Prop_path default value was
// processed, causing Boxer to crash when launching the emulator from
// the GUI.
TEST(ConfigDir, DOSBoxInitImplicitlyInitialises)
{
    // ensure the global control pointer is valid
    // we only need an empty command line
    CommandLine cmdline(0, nullptr);
    control = std::make_unique<Config>(&cmdline);

    // Intentionally avoid calling InitConfigDir() here; the function
    // under test should do it internally now.
    DOSBOX_Init();

    // After initialization we should have a non-empty config directory
    // regardless of the environment.
    auto dir = GetConfigDir();
    EXPECT_FALSE(dir.empty());
}
