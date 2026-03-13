#include <stdint.h>
void GFX_SetTitle(const int32_t cycles, const bool paused);
void GFX_SetTitle(const int32_t cycles, const bool paused) { }

bool MIDI_Available() {
    extern bool boxer_MIDIAvailable(void);
    return boxer_MIDIAvailable();
}

void GFX_CenterMouse() {}
