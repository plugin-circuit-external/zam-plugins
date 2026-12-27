// Lines, dots, turned pictures and numbers for zam-plugins, drawn with NanoVG: OpenGL ES has neither glBegin nor a matrix stack.
// All of a picture goes into one NanoVG frame, which is much cheaper than one for each widget. ZamKnob ends it.

#ifndef DGL_ZAM_PAINT_HPP_INCLUDED
#define DGL_ZAM_PAINT_HPP_INCLUDED

#include "../dpf/dgl/NanoVG.hpp"
#include "../dpf/dgl/SubWidget.hpp"
#include "../dpf/dgl/Window.hpp"

#include <cmath>
#include <vector>

START_NAMESPACE_DGL

class ZamPaint
{
public:
    // One for each window, and the page has only one. It stays until the page closes, as its GL context does
    static ZamPaint& get()
    {
        static ZamPaint* const paint = new ZamPaint;
        return *paint;
    }

    // Coordinates are those of the widget, before any scaling of the window
    NanoVG& begin(Widget& widget)
    {
        const Size<uint> window(widget.getWindow().getSize());
        const float scale = window.getWidth() / static_cast<float>(DISTRHO_UI_DEFAULT_WIDTH);

        if (! open)
        {
            vg.beginFrame(window.getWidth(), window.getHeight());
            open = true;
        }

        vg.reset();
        if (const SubWidget* const sub = dynamic_cast<const SubWidget*>(&widget))
            vg.translate(std::round(sub->getAbsoluteX() * scale), std::round(sub->getAbsoluteY() * scale));
        vg.scale(scale, scale);
        return vg;
    }

    void end(Widget& widget)
    {
        if (! open)
            return;
        const Size<uint> window(widget.getWindow().getSize());
        glViewport(0, 0, static_cast<GLsizei>(window.getWidth()), static_cast<GLsizei>(window.getHeight()));
        vg.endFrame();
        open = false;
    }

    // The parts of a curve where both ends lie between the upper and the lower edge of the area
    void curve(const float* x, const float* y, int from, int to, const Rectangle<int>& area, float width, const Color& color)
    {
        const float top = area.getY(), bottom = area.getY() + area.getHeight();
        bool inside = false;

        vg.beginPath();
        for (int i = from; i < to; ++i)
        {
            const bool now = y[i] > top && y[i] < bottom;
            if (now && inside)
                vg.lineTo(x[i], y[i]);
            else if (now)
                vg.moveTo(x[i], y[i]);
            inside = now;
        }
        stroke(width, color);
    }

    void line(float x1, float y1, float x2, float y2, float width, const Color& color)
    {
        vg.beginPath();
        vg.moveTo(x1, y1);
        vg.lineTo(x2, y2);
        stroke(width, color);
    }

    void dot(float x, float y, float size, const Color& color)
    {
        vg.beginPath();
        vg.circle(x, y, size / 2);
        vg.fillColor(color);
        vg.fill();
    }

    // A picture that all knobs of a window share is uploaded once
    const NanoImage& picture(const Image& image)
    {
        for (const Picture& p : pictures)
            if (p.data == image.getRawData())
                return *p.image;

        pictures.push_back({ image.getRawData(), new NanoImage(vg.createImageFromRawMemory(image.getWidth(), image.getHeight(),
                                                                                           reinterpret_cast<const uchar*>(image.getRawData()), 0,
                                                                                           image.getFormat())) });
        return *pictures.back().image;
    }

private:
    struct Picture { const char* data; const NanoImage* image; };

    NanoVG vg;
    std::vector<Picture> pictures;
    bool open;

    ZamPaint()
        : vg(NanoVG::CREATE_ANTIALIAS),
          open(false)
    {
        vg.loadSharedResources();
    }

    void stroke(float width, const Color& color)
    {
        vg.strokeWidth(width);
        vg.strokeColor(color);
        vg.stroke();
    }
};

END_NAMESPACE_DGL

#endif
