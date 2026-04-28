#include "VisualizerElement.hpp"
#include "../Event.hpp"
#include "../EventQueue.hpp"
#include "../SoundPlayer.hpp"
#include "../FFTAnalyzer.hpp"

VisualizerElement::VisualizerElement(int resx, int resy, int numBars,
                                     const std::string& colorFile, const std::string& bwFile)
    : GUIElement(), vis(resx, resy, numBars),
      colorFile(colorFile), bwFile(bwFile),
      resx(resx), resy(resy), numBars(numBars)
{
}

void VisualizerElement::Draw(Screen& screen, const vec2& /*offset*/) const
{
    if (!active) return;

    Uint64 now = SDL_GetTicks();
    if (now - lastTick < static_cast<Uint64>(FRAME_DELAY_MS)) return;
    lastTick = now;

    if (liveMode) {
        SoundPlayer& sp = SoundPlayer::getInstance();
        auto intensities = FFTAnalyzer::compute(
            sp.getSamples(), sp.getCurrentSampleOffset(), FFT_SIZE, numBars, 44100);
        vis.drawLive(screen, intensities);
    } else {
        if (!paused)
            frame = (frame + 1) % totalFrames;
        vis.drawFrame(screen, frame, true);
    }
}

bool VisualizerElement::handleEvent(Event* e, const vec2& /*offset*/)
{
    if (e->type == EventType::LAUNCH_VISUALIZER)
    {
        frame    = 0;
        paused   = false;
        useColor = true;
        lastTick = SDL_GetTicks();

        // prefer real-time FFT if a WAV was loaded into SoundPlayer
        if (!SoundPlayer::getInstance().getSamples().empty()) {
            liveMode = true;
            active   = true;
            EventQueue::getInstance().pushEvent(new ShowEvent("main", false));
        } else {
            liveMode = false;
            bool loaded = vis.load(colorFile);
            if (!loaded) loaded = vis.load(bwFile);
            if (loaded) {
                totalFrames = vis.frameCount();
                active      = true;
                EventQueue::getInstance().pushEvent(new ShowEvent("main", false));
            }
        }
        return true;
    }

    if (!active) return false;

    if (e->type == EventType::KEY)
    {
        KeyEvent* ke = static_cast<KeyEvent*>(e);
        switch (ke->keycode)
        {
        case SDLK_ESCAPE:
            active   = false;
            liveMode = false;
            SoundPlayer::getInstance().stop();
            EventQueue::getInstance().pushEvent(new ShowEvent("main", true));
            return true;
        case SDLK_SPACE:
        {
            useColor = !useColor;
            const std::string& newFile = useColor ? colorFile : bwFile;
            if (vis.load(newFile))
            {
                frame       = 0;
                totalFrames = vis.frameCount();
            }
            return true;
        }
        case SDLK_P:
            paused = !paused;
            return true;
        default:
            break;
        }
    }

    // Consume all other events while active so they don't reach the menu.
    return true;
}

int  VisualizerElement::getResx()      const { return resx; }
int  VisualizerElement::getResy()      const { return resy; }
int  VisualizerElement::getNumBars()   const { return numBars; }
const std::string& VisualizerElement::getColorFile() const { return colorFile; }
const std::string& VisualizerElement::getBwFile()    const { return bwFile; }
