/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (PROBLEM 10) */
/* A picture of the editor (a PNG), without a window: for checking the panel's drawing.
 *   Problem10Shot out.png [scale] [zoom x y w h: a part of the panel, magnified]  */
#include "PluginEditor.h"

int main(int argc, char **argv)
{
    juce::ScopedJuceInitialiser_GUI gui;
    juce::String out = argc > 1 ? argv[1] : "shot.png";
    float scale = argc > 2 ? (float)std::atof(argv[2]) : 1.0f;
    if (out == "wood.png") {   /* (the walnut alone, for checking it) */
        juce::Image w(juce::Image::RGB, 200, 300, true);
        juce::Graphics g(w);
        p10ui::drawWood(g, {0.0f, 0.0f, 44.0f, 300.0f}, 1.0f, 13, true);
        p10ui::drawWood(g, {60.0f, 0.0f, 44.0f, 300.0f}, 1.0f, 14, true);
        p10ui::drawWood(g, {120.0f, 280.0f, 80.0f, 16.0f}, 1.0f, 12, false);
        juce::FileOutputStream os{juce::File::getCurrentWorkingDirectory().getChildFile(out)};
        juce::PNGImageFormat().writeImageToStream(w, os);
        return 0;
    }
    Problem10Processor proc;
    juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory).getChildFile("PROBLEM10").getChildFile("welcome.txt").replaceWithText("seen");
    proc.setGlobal(p10::G_MODE, p10::MO_LAYER);   /* (the voices block lit as it would be in use) */
    proc.setValue(0, p10::P_A_PULSE, 1);
    proc.setValue(0, p10::P_KBD, p10::KB_HALF);
    std::unique_ptr<juce::AudioProcessorEditor> ed(proc.createEditor());
    ed->setSize(Problem10Panel::W, Problem10Panel::H);
    for (auto *c : ed->getChildren())
        if (auto *pn = dynamic_cast<Problem10Panel *>(c))
            for (auto *k : pn->getChildren())
                if (auto *lv = dynamic_cast<Problem10Panel::Live *>(k))
                    lv->poll();
    juce::Image img(juce::Image::RGB, (int)(Problem10Panel::W * scale), (int)(Problem10Panel::H * scale), true);
    {
        juce::Graphics g(img);
        g.addTransform(juce::AffineTransform::scale(scale));
        ed->paintEntireComponent(g, true);
    }
    if (argc > 7) {   /* a part, magnified 3x */
        juce::Rectangle<int> r(std::atoi(argv[3]), std::atoi(argv[4]), std::atoi(argv[5]), std::atoi(argv[6]));
        juce::Image z(juce::Image::RGB, r.getWidth() * 3, r.getHeight() * 3, true);
        juce::Graphics g(z);
        g.addTransform(juce::AffineTransform::translation((float)-r.getX(), (float)-r.getY()).scaled(3.0f));
        ed->paintEntireComponent(g, true);
        juce::File(argv[7]).deleteFile();
        juce::FileOutputStream os{juce::File(argv[7])};
        juce::PNGImageFormat().writeImageToStream(z, os);
    }
    juce::File(out).deleteFile();
    juce::FileOutputStream os{juce::File(out)};
    juce::PNGImageFormat().writeImageToStream(img, os);
    return 0;
}
