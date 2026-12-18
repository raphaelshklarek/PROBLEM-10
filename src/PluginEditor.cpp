/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (PROBLEM 10) */
/* (a stand-in while the panel is built: the host's generic editor - never released like this) */
#include "PluginProcessor.h"

juce::AudioProcessorEditor *Problem10Processor::createEditor() { return new juce::GenericAudioProcessorEditor(*this); }
