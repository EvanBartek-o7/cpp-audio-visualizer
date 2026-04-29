#ifndef VISUALIZERELEMENT_HPP
#define VISUALIZERELEMENT_HPP

#include "GUIElement.hpp"
#include "../Visualizer.hpp"
#include <string>

class VisualizerElement : public GUIElement
{
public:
    VisualizerElement(int resx, int resy, int numBars,
                      const std::string& colorFile, const std::string& bwFile);

    void Draw(Screen& screen, const vec2& offset) const override;
    bool handleEvent(Event* e, const vec2& offset) override;

    int  getResx()      const;
    int  getResy()      const;
    int  getNumBars()   const;
    const std::string& getColorFile() const;
    const std::string& getBwFile()    const;

private:
    mutable Visualizer  vis;
    std::string         colorFile;
    std::string         bwFile;
    int                 resx;
    int                 resy;
    int                 numBars;

    bool                active    = false;
    mutable bool        liveMode  = false;
    mutable bool        useColor  = true;
    mutable bool        paused    = false;
    mutable int         frame       = 0;
    mutable int         totalFrames = 0;

    static constexpr int FFT_SIZE = 2048;
};

#endif
