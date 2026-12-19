/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (PROBLEM 10) */
/* A picture of the editor (a PNG), without a window: for checking the panel's drawing.
 *   Problem10Shot out.png [scale] [zoom x y w h: a part of the panel, magnified]
 *   Problem10Shot write out.png: the window that names a program, typed into and saved (the same home)
 *   Problem10Shot menu out.png [window width]: the program list open under its display (writes two programs: run it in a throwaway home) */
#include "PluginEditor.h"
#if JUCE_MAC
#include <CoreFoundation/CoreFoundation.h>
#endif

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
    const bool menu = out == "menu" && argc > 2;
    if (menu) {
        proc.writeProgram(0, "Warm Brass");
        proc.writeProgram(0, "A very long program name");
        proc.setCurrentProgram(1);
    }
    juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory).getChildFile("PROBLEM10").getChildFile("welcome.txt").replaceWithText("seen");
    proc.setGlobal(p10::G_MODE, p10::MO_LAYER);   /* (the voices block lit as it would be in use) */
    std::unique_ptr<juce::AudioProcessorEditor> ed(proc.createEditor());
    ed->setSize(Problem10Panel::W, Problem10Panel::H);
    for (auto *c : ed->getChildren())
        if (auto *pn = dynamic_cast<Problem10Panel *>(c))
            for (auto *k : pn->getChildren())
                if (auto *lv = dynamic_cast<Problem10Panel::Live *>(k))
                    lv->poll();
    if (menu) {
        if (argc > 3)
            ed->setSize(std::atoi(argv[3]), std::atoi(argv[3]) * Problem10Panel::H / Problem10Panel::W);
        ed->addToDesktop(0);
        ed->setTopLeftPosition(0, 60);
        ed->setVisible(true);
        juce::Component *box = nullptr;
        for (auto *c : ed->getChildren())
            if (auto *pn = dynamic_cast<Problem10Panel *>(c))
                if ((box = pn->findChildWithID("name")) != nullptr)
                    pn->programMenu(*box);
        auto *w = juce::Component::getCurrentlyModalComponent();
        if (box == nullptr || w == nullptr)
            return 1;
        auto b = box->getScreenBounds(), m = w->getScreenBounds();
        std::printf("display x %d..%d bottom %d | list x %d..%d top %d, %d high\n", b.getX(), b.getRight(), b.getBottom(), m.getX(), m.getRight(),
                    m.getY(), m.getHeight());
        for (int i = 0; i < 3; i++)   /* (the third program as if under the mouse) */
            w->keyPressed(juce::KeyPress(juce::KeyPress::downKey));
        auto area = b.getUnion(m).expanded(60, 20);
        juce::Image pic(juce::Image::RGB, area.getWidth() * 3, area.getHeight() * 3, true);
        for (juce::Component *c : {(juce::Component *)ed.get(), w}) {
            auto at = c->getScreenBounds();
            juce::Graphics g(pic);
            auto k = (float)at.getWidth() / (float)c->getWidth();
            g.addTransform(juce::AffineTransform::scale(k).translated((float)(at.getX() - area.getX()), (float)(at.getY() - area.getY())).scaled(3.0f));
            c->paintEntireComponent(g, true);
        }
        juce::PopupMenu::dismissAllActiveMenus();
        juce::File(argv[2]).deleteFile();
        juce::FileOutputStream os{juce::File(argv[2])};
        juce::PNGImageFormat().writeImageToStream(pic, os);
        return 0;
    }
#if JUCE_MAC
    if (out == "write" && argc > 2) {
        /* messages delivered until it is so (two seconds at most) */
        auto until = [](std::function<bool()> done) {
            for (auto end = juce::Time::getMillisecondCounter() + 2000; !done() && juce::Time::getMillisecondCounter() < end;)
                CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.01, true);
            return done();
        };
        auto name = [] { return juce::String("Tool Test"); };
        Problem10Processor::fileFor(name()).deleteFile();
        ed->addToDesktop(0);
        ed->setVisible(true);
        Problem10Panel *pn = nullptr;
        for (auto *c : ed->getChildren())
            if (auto *q = dynamic_cast<Problem10Panel *>(c))
                pn = q;
        auto shot = [&](const juce::String &file) {
            auto area = ed->getLocalArea(pn, juce::Rectangle<int>(1080, 340, 320, 210));
            juce::File(file).deleteFile();
            juce::FileOutputStream os{juce::File(file)};
            juce::PNGImageFormat().writeImageToStream(ed->createComponentSnapshot(area, true, 3.0f), os);
        };
        auto box = [&] { return ed->findChildWithID("write"); };
        pn->writeDialog();
        auto *keys = box() != nullptr ? dynamic_cast<juce::TextEditor *>(box()->findChildWithID("keys")) : nullptr;
        if (keys == nullptr)
            return 1;
        shot(argv[2]);
        keys->keyPressed(juce::KeyPress(juce::KeyPress::escapeKey));
        const bool cancelled = until([&] { return box() == nullptr; });
        if (!cancelled)
            return 1;
        pn->writeDialog();
        keys = dynamic_cast<juce::TextEditor *>(box()->findChildWithID("keys"));
        keys->insertTextAtCaret(name());
        shot(juce::String(argv[2]).replace(".png", "-typed.png"));
        keys->keyPressed(juce::KeyPress(juce::KeyPress::returnKey));
        const bool saved = until([&] { return box() == nullptr; }) && Problem10Processor::fileFor(name()).existsAsFile() && proc.programName(0) == name();
        std::printf("Esc closes: %s, typed and Enter saves: %s\n", cancelled ? "yes" : "NO", saved ? "yes" : "NO");
        return cancelled && saved ? 0 : 1;
    }
#endif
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
