#include "gtest/gtest.h"

#include "cross.h"      // for InitConfigDir/GetConfigDir
#include "dosbox.h"     // for DOSBOX_Init and control
#include "control.h"    // for Config
#include "hardware/mixer.h" // for MIXER_FindChannel
#include "hardware/sblaster.h" // declare SBLASTER_Init

// Regression test for bug where SBLASTER_Init asserted if mixer was
// disabled by configuration but OPL support was requested.  The behaviour
// should be safe: initialization ought to complete and the OPL channel
// may be absent.
TEST(SBLASTER, MixerDisabledDoesNotCrash)
{
    CommandLine cmdline(0, nullptr);
    control = std::make_unique<Config>(&cmdline);

    // Prepare a minimal sblaster section with mixer turned off and an
    // OPL mode so the problematic branch is exercised.
    Section_prop *sbsec = control->GetSection("sblaster");
    sbsec->Set_bool("sbmixer", false);
    sbsec->Set_string("oplmode", "opl2");

    // Running DOSBOX_Init will call SBLASTER_Init internally.
    DOSBOX_Init();

    // Mixer channel should not exist since mixer is disabled.
    auto chan = MIXER_FindChannel("OPL");
    EXPECT_EQ(chan, nullptr);
}
