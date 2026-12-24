#include "draw/artwork.hpp"
#include "draw/colors.hpp"

#include <algorithm>
#include <utility>

#include <windows.h>
#include <objidl.h>
namespace Gdiplus {
using std::max;
using std::min;
}
#include <gdiplus.h>

namespace casino {

using Gdiplus::GraphicsPath;
using Gdiplus::PointF;

namespace {

class Drawing {
public:
    Drawing()
    {
        Gdiplus::GdiplusStartupInput input;
        Gdiplus::GdiplusStartup(&token, &input, nullptr);
    }
    ~Drawing() { Gdiplus::GdiplusShutdown(token); }
    Drawing(const Drawing&) = delete;
    Drawing& operator=(const Drawing&) = delete;

private:
    ULONG_PTR token = 0;
};

void polygon(GraphicsPath& path, std::initializer_list<PointF> points)
{
    path.AddPolygon(points.begin(), static_cast<INT>(points.size()));
}

void circle(GraphicsPath& path, float x, float y, float radius)
{
    path.AddEllipse(x - radius, y - radius, radius * 2, radius * 2);
}

void rounded(GraphicsPath& path, float across, float down)
{
    path.AddArc(0.f, 0.f, across, down, 180, 90);
    path.AddArc(24 - across, 0.f, across, down, 270, 90);
    path.AddArc(24 - across, 24 - down, across, down, 0, 90);
    path.AddArc(0.f, 24 - down, across, down, 90, 90);
    path.CloseFigure();
}

void outline(GraphicsPath& path, Shape shape)
{
    switch (shape) {
    case Shape::block:
        polygon(path, {{0, 0}, {24, 0}, {24, 24}, {0, 24}});
        break;
    case Shape::disc:
    case Shape::dot:
        circle(path, 12, 12, 12);
        break;
    case Shape::gem:
        polygon(path, {{6, 3}, {18, 3}, {22, 9}, {12, 21}, {2, 9}});
        break;
    case Shape::diamond:
        polygon(path, {{12, 2}, {20, 12}, {12, 22}, {4, 12}});
        break;
    case Shape::left:
        polygon(path, {{16, 3}, {7, 12}, {16, 21}, {18, 19}, {11, 12}, {18, 5}});
        break;
    case Shape::right:
        polygon(path, {{8, 3}, {17, 12}, {8, 21}, {6, 19}, {13, 12}, {6, 5}});
        break;
    case Shape::bell:
        path.AddArc(5.f, 2.f, 14.f, 14.f, 180.f, 180.f);
        path.AddLine(19.f, 9.f, 19.f, 14.f);
        path.AddLine(21.f, 18.f, 3.f, 18.f);
        path.AddLine(3.f, 18.f, 5.f, 14.f);
        path.CloseFigure();
        path.AddArc(9.f, 16.5f, 6.f, 6.f, 0.f, 180.f);
        path.CloseFigure();
        break;
    case Shape::cherry:
        circle(path, 7, 17, 5);
        circle(path, 17, 17.5f, 4.5f);
        path.StartFigure();
        path.AddLine(17.f, 2.f, 18.f, 3.5f);
        path.AddBezier(18.f, 3.5f, 13.f, 5.f, 9.5f, 8.f, 8.f, 12.5f);
        path.AddLine(8.f, 12.5f, 6.2f, 11.9f);
        path.AddBezier(6.2f, 11.9f, 7.8f, 6.7f, 11.5f, 3.5f, 17.f, 2.f);
        path.CloseFigure();
        path.AddLine(16.5f, 3.f, 18.3f, 2.7f);
        path.AddBezier(18.3f, 2.7f, 19.1f, 6.2f, 19.1f, 9.7f, 18.f, 13.3f);
        path.AddLine(18.f, 13.3f, 16.2f, 12.8f);
        path.AddBezier(16.2f, 12.8f, 17.2f, 9.5f, 17.2f, 6.3f, 16.5f, 3.f);
        path.CloseFigure();
        break;
    case Shape::reels:
        for (float x : {2.f, 9.25f, 16.5f})
            path.AddRectangle(Gdiplus::RectF(x, 5, 5.5f, 14));
        break;
    case Shape::rise:
        path.AddBezier(2.f, 19.f, 10.f, 19.f, 15.f, 15.f, 17.5f, 8.f);
        for (const auto& [x, y] : {std::pair{13.f, 8.f}, {13.f, 5.f}, {22.f, 5.f}, {22.f, 14.f}, {19.f, 14.f}, {19.f, 9.5f}}) {
            PointF from;
            path.GetLastPoint(&from);
            path.AddLine(from, PointF(x, y));
        }
        path.AddBezier(19.f, 9.5f, 16.f, 17.5f, 10.f, 22.f, 2.f, 22.f);
        path.CloseFigure();
        break;
    case Shape::heart:
        path.AddBezier(12.f, 21.f, 5.f, 15.f, 2.f, 12.f, 2.f, 8.f);
        path.AddBezier(2.f, 8.f, 2.f, 2.f, 10.f, 1.f, 12.f, 6.5f);
        path.AddBezier(12.f, 6.5f, 14.f, 1.f, 22.f, 2.f, 22.f, 8.f);
        path.AddBezier(22.f, 8.f, 22.f, 12.f, 19.f, 15.f, 12.f, 21.f);
        path.CloseFigure();
        break;
    case Shape::spade:
        path.AddBezier(12.f, 2.f, 16.f, 7.f, 21.f, 9.f, 21.f, 14.f);
        path.AddBezier(21.f, 14.f, 21.f, 18.5f, 16.f, 20.f, 13.4f, 17.5f);
        path.AddLine(15.f, 22.f, 9.f, 22.f);
        path.AddLine(9.f, 22.f, 10.6f, 17.5f);
        path.AddBezier(10.6f, 17.5f, 8.f, 20.f, 3.f, 18.5f, 3.f, 14.f);
        path.AddBezier(3.f, 14.f, 3.f, 9.f, 8.f, 7.f, 12.f, 2.f);
        path.CloseFigure();
        break;
    case Shape::club:
        circle(path, 12, 6.7f, 4.7f);
        circle(path, 7.2f, 13.6f, 4.7f);
        circle(path, 16.8f, 13.6f, 4.7f);
        polygon(path, {{10.5f, 9}, {13.5f, 9}, {13.5f, 16}, {15, 22}, {9, 22}, {10.5f, 16}});
        break;
    case Shape::card:
        rounded(path, 24 * 32 / 156.f, 24 * 32 / 220.f);
        break;
    case Shape::tile:
        rounded(path, 24 * 32 / 100.f, 24 * 32 / 100.f);
        break;
    case Shape::mine:
        circle(path, 12, 12, 6.5f);
        polygon(path, {{11, 1.5f}, {13, 1.5f}, {13, 22.5f}, {11, 22.5f}});
        polygon(path, {{1.5f, 11}, {22.5f, 11}, {22.5f, 13}, {1.5f, 13}});
        polygon(path, {{5.3f, 3.9f}, {20.1f, 18.7f}, {18.7f, 20.1f}, {3.9f, 5.3f}});
        polygon(path, {{18.7f, 3.9f}, {20.1f, 5.3f}, {5.3f, 20.1f}, {3.9f, 18.7f}});
        break;
    case Shape::bars:
        for (const auto& [x, y] : {std::pair{3.f, 13.f}, {9.75f, 8.f}, {16.5f, 3.f}})
            path.AddRectangle(Gdiplus::RectF(x, y, 4.5f, 21 - y));
        break;
    }
}

void paint(Gdiplus::Graphics& graphics, Shape shape, float x, float y, float width, float height, Color color)
{
    GraphicsPath path(Gdiplus::FillModeWinding);
    outline(path, shape);
    Gdiplus::Matrix place(width / 24, 0, 0, height / 24, x, y);
    path.Transform(&place);
    const Gdiplus::SolidBrush brush(Gdiplus::Color(color.a, color.r, color.g, color.b));
    graphics.FillPath(&brush, &path);
}

Picture copy(Gdiplus::Bitmap& bitmap)
{
    Picture picture{static_cast<int>(bitmap.GetWidth()), static_cast<int>(bitmap.GetHeight()), {}};
    picture.pixels.resize(static_cast<std::size_t>(picture.width) * picture.height * 4);
    Gdiplus::Rect area(0, 0, picture.width, picture.height);
    Gdiplus::BitmapData data;
    if (bitmap.LockBits(&area, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &data) != Gdiplus::Ok)
        return {};
    auto* out = picture.pixels.data();
    for (int y = 0; y < picture.height; ++y) {
        const auto* row = static_cast<const std::uint8_t*>(data.Scan0) + static_cast<std::ptrdiff_t>(y) * data.Stride;
        for (int x = 0; x < picture.width; ++x, row += 4, out += 4) {
            out[0] = row[2];
            out[1] = row[1];
            out[2] = row[0];
            out[3] = row[3];
        }
    }
    bitmap.UnlockBits(&data);
    return picture;
}

void smooth(Gdiplus::Graphics& graphics)
{
    graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
}

}

Picture draw_sheet()
{
    const Drawing drawing;
    Gdiplus::Bitmap bitmap(sheet_size, sheet_size, PixelFormat32bppARGB);
    {
        Gdiplus::Graphics graphics(&bitmap);
        smooth(graphics);
        for (auto shape : {Shape::block, Shape::disc, Shape::gem, Shape::spade, Shape::heart, Shape::club, Shape::diamond,
                           Shape::left, Shape::right, Shape::reels, Shape::rise,
                           Shape::bell, Shape::cherry, Shape::dot,
                           Shape::card, Shape::tile, Shape::mine, Shape::bars}) {
            const auto [x, y, width, height] = region(shape);
            paint(graphics, shape, static_cast<float>(x), static_cast<float>(y), static_cast<float>(width),
                  static_cast<float>(height), {});
        }
    }
    auto sheet = copy(bitmap);
    for (std::size_t i = 0; i < sheet.pixels.size(); i += 4)
        std::fill_n(sheet.pixels.begin() + static_cast<std::ptrdiff_t>(i), 3, std::uint8_t{255});
    return sheet;
}

Picture draw_icon()
{
    const Drawing drawing;
    Gdiplus::Bitmap bitmap(128, 128, PixelFormat32bppARGB);
    {
        Gdiplus::Graphics graphics(&bitmap);
        smooth(graphics);
        GraphicsPath plate;
        constexpr float corner = 56;
        plate.AddArc(0.f, 0.f, corner, corner, 180, 90);
        plate.AddArc(128 - corner, 0.f, corner, corner, 270, 90);
        plate.AddArc(128 - corner, 128 - corner, corner, corner, 0, 90);
        plate.AddArc(0.f, 128 - corner, corner, corner, 90, 90);
        plate.CloseFigure();
        const auto ice = colors::ice;
        const Gdiplus::SolidBrush brush(Gdiplus::Color(255, ice.r, ice.g, ice.b));
        graphics.FillPath(&brush, &plate);
        paint(graphics, Shape::gem, 24, 26, 80, 80, colors::background);
    }
    return copy(bitmap);
}

}
