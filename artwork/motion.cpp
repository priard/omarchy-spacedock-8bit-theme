// Native-pixel motion for the 32:9 set. All timing is relative to the
// uncompressed still, including the anchors for the rocket and the tether.
#include "scenes.h"
#include <QDir>
#include <iostream>
#include <numbers>
#include <vector>

namespace {
constexpr int W = 7680, H = 2160;
constexpr QRgb ink = 0xff06071a, mint = 0xff65f5d4, warm = 0xffffbb74, cream = 0xfffff4d7;
constexpr double tau = 2 * std::numbers::pi;
using scenes::blend;
using scenes::smooth;

QRgb *line(QImage &frame, int y) {
    return reinterpret_cast<QRgb *>(frame.scanLine(y));
}
void star(QImage &frame, int x, int y, int r, QRgb color) {
    if (r < 3 || x < r || y < r || x + r >= W || y + r >= H)
        return;
    for (int j = -r; j <= r; j++) {
        int dx = std::max(1, qRound(r * .32 / (1 + std::abs(j) * .24) - .5));
        if (std::abs(j) <= r / 18)
            dx = r;
        std::fill_n(line(frame, y + j) + x - dx, dx * 2 + 1, color);
    }
}

// Read the actual ink of each terminal glyph. The individual glyphs stay
// upright on the display while their positions follow the suit and cable.
struct Glyph {
    int x, y;
    QRgb color;
    unsigned char mask[11]{};
};

std::vector<Glyph> alphabet(const QImage &src) {
    std::vector<Glyph> result;
    for (int y = 3; y + 10 < H; y += 14)
        for (int x = 1; x + 6 < W; x += 9) {
            Glyph cell{x, y, ink};
            for (int j = 0; j < 11; j++)
                for (int i = 0; i < 7; i++) {
                    const auto c = src.pixel(x + i, y + j);
                    if (c == ink)
                        continue;
                    cell.color = c;
                    cell.mask[j] |= 1 << i;
                }
            if (cell.color != ink)
                result.push_back(cell);
        }
    return result;
}

void spacewalk(QImage &dst, const std::vector<Glyph> &glyphs, double phase, bool loop) {
    dst.fill(ink);
    // Periodic free flight, or one braked approach to the wallpaper pose.
    double a = phase * tau;
    double tail = 1 - smooth(phase);
    double roll = loop ? .054 * std::sin(a) : -.23 * tail;
    double tx = loop ? 108 * std::sin(a) : 695 * tail;
    double ty = loop ? 90 * std::sin(2 * a) : 54 * tail;
    double ca = std::cos(roll), sa = std::sin(roll);
    double sweep = loop ? std::fmod(phase * 2 + .94, 1.) : phase;
    auto pixels = reinterpret_cast<QRgb *>(dst.bits());
    for (const Glyph &g : glyphs) {
        double x = g.x, y = g.y;
        QRgb c = g.color;
        const bool suit = x > 2760 && x < 4360 && y > 185 && !(x < 3150 && y > 1480);
        const bool tether = x >= 4360 && y > 532 && y < 1175;
        if (suit || tether) {
            double u = x - 3650, v = y - 1050;
            // Keep the backpack end attached. The displacement propagates
            // along the line with finite speed and fades at the far end.
            double dist = std::max(0., x - 4360);
            double gain = 1 - smooth(dist / 3020.);
            x += gain * (tx + (ca - 1) * u - sa * v);
            y += gain * (ty + sa * std::min(u, 710.) + (ca - 1) * v);
            if (tether) {
                double wave = loop ? std::sin(a - dist * .0037) + std::sin(dist * .0037)
                                   : std::sin(a - dist * .0037) * tail;
                y += 110 * smooth(dist / 400) * gain * wave;
                double glint = std::abs(dist - (phase * 4400 - 500));
                if (glint < 130)
                    c = blend(c, cream, .95 * smooth(1 - glint / 130));
            }
            // A glint crosses only the warm, reflective part of the visor.
            if (g.x > 3140 && g.x < 3710 && g.y < 750 && qRed(c) > qBlue(c)) {
                double d = std::abs(g.x + .45 * g.y - (3020 + sweep * 1250));
                if (d < 94)
                    c = blend(c, cream, smooth(1 - d / 94));
            }
            if (!loop) {
                double front = smooth((phase * 3900 - std::min(g.x - 2350, 2890) + 100) / 650);
                c = blend(blend(ink, mint, qGray(c) / 255.), c, front);
            }
        } else if (loop) {
            double shift = std::sin(a + std::floor(x / 360)) - std::sin(std::floor(x / 360));
            c = blend(c, shift > 0 ? cream : ink, std::abs(shift) * .27);
        }
        int px = qRound(x), py = qRound(y);
        if (px < 0 || px + 6 >= W || py < 0 || py + 10 >= H)
            continue;
        for (int j = 0; j < 11; ++j) {
            auto row = pixels + (py + j) * W + px;
            for (int i = 0; i < 7; ++i)
                if (g.mask[j] & (1 << i))
                    row[i] = c;
        }
    }
    // A pair of distant, staggered meteors. Neither crosses the loop seam.
    for (int k = 0; k < 2; k++) {
        double t = loop ? (phase - .12 - .48 * k) * 4.3 : (phase - .06 - .27 * k) * 2.1;
        if (t <= 0 || t >= 1)
            continue;
        double power = std::sin(t * tau / 2);
        for (int i = 0; i < 54; ++i) {
            int x = qRound((k ? 5640 : 3050) - t * 1380 + i * 5),
                y = qRound((k ? 106 : 82) + t * 490 - i * 1.78);
            if (y > 0)
                std::fill_n(line(dst, y) + x, 5, blend(ink, k ? mint : cream, power * (1 - i / 54.)));
            if (!i)
                star(dst, x, y, qRound(17 * power), cream);
        }
    }
}

// Launch on an independent sprite plane. The original plume is progressively
// uncovered below the moving nozzle, with incandescent motes in its wake.
void launch(QImage &dst, const QImage &src, double t) {
    dst = src.copy();
    int dy = qRound(545 * (1 - smooth(t)));
    if (!dy)
        return;
    QRgb sky = src.pixel(4220, 520);
    for (int y = 484; y < 870 + dy; ++y) {
        auto row = line(dst, y);
        int width = y < 898 ? 78 : qRound(23 + (y - 870) * .042);
        for (int x = 4347 - width; x <= 4347 + width; ++x) {
            if (y < 1080) {
                if (y < 898 || qRed(row[x]) > 100)
                    row[x] = sky;
            } else
                row[x] = src.pixel(x - width - 58, y);
        }
    }
    for (int y = 490; y < 894; ++y) {
        auto row = line(dst, y + dy);
        for (int x = 4272; x <= 4423; ++x) {
            auto col = src.pixel(x, y);
            if (col != sky && (y < 869 || std::abs(x - 4347) > 17))
                row[x] = col;
        }
    }
    double heat = std::sin(t * tau * .5);
    int nozzle = 868 + dy;
    for (int y = nozzle; y < 1510; y++) {
        auto row = line(dst, y);
        double v = std::min(1., (y - nozzle) / 140.);
        int width = qRound(14 + v * (5 + (y - 870) * .039) + 3 * heat * std::sin(y * .19 + t * 75));
        for (int x = 4347 - width; x <= 4347 + width; ++x)
            row[x] = blend(row[x], std::abs(x - 4347) > width - 3 ? warm : cream,
                           heat * (1 - smooth((y - 1410) / 100.)));
    }
    for (int i = 0; i < 130; ++i) {
        double f = std::fmod(i * .618034 + 3 * t, 1.);
        int y = nozzle + qRound(35 + f * 360);
        int x = 4347 + qRound((30 + 135 * f) * std::sin(i * 4.8));
        if (y >= 1520 || y <= nozzle + 23)
            continue;
        star(dst, x, y, qRound(9 * (1 - f) * heat), i % 4 ? warm : cream);
    }
    for (int x : {4181, 4534})
        star(dst, x, 1222, qRound(30 * heat * (1 + std::cos(t * 6 * tau))), cream);
}

// Move a terminator over the spherical disc. The rings in front stay
// illuminated. A point light follows the projected orbit, then disappears.
void eclipse(QImage &dst, const QImage &src, double t) {
    dst = src.copy();
    auto data = reinterpret_cast<QRgb *>(dst.bits());
    const double sun = std::lerp(.96, -1.05, smooth(t));
    const double amber = 1 - smooth((t - .05) / .84);
#pragma omp parallel for
    for (int y = 0; y < H; y++) {
        const double v = (y - 1080) / 773.;
        auto row = data + W * y;
        for (int x = 0; x < W; x++) {
            if (row[x] == ink)
                continue;
            double u = (x - 3840) / 773.;
            double r2 = u * u + v * v;
            const double arc = .39 * std::sqrt(std::max(0., 1 - u * u / 4.15));
            bool rings = std::abs(v + .36 * u - arc) < .105;
            double lit = 1;
            if (r2 < 1 && !rings) {
                double edge = std::sqrt(std::max(0., 1 - v * v));
                lit = .085 + .915 * smooth((u - sun * edge + .08) / .16);
                if (r2 > .994)
                    lit = 1;
            }
            row[x] = blend(ink, blend(mint, warm, amber), lit);
        }
    }
    double power = std::sin(t * tau * .5);
    for (int i = 0; i < 110; ++i) {
        double a = 3.41 - 3.48 * smooth(t) + .0018 * i;
        double u = 1740 * std::cos(a);
        int x = qRound(3840 + u), y = qRound(1080 - .36 * u + 305 * std::sin(a));
        auto c = blend(ink, cream, (1. - i / 110.) * power);
        if (i == 0)
            star(dst, x, y, qRound(69 * power), cream);
        else if (i > 10)
            std::fill_n(line(dst, y) + x, 4, c);
    }
}
} // namespace

int main(int argc, char **argv) {
    if (argc != 2 && argc != 3)
        return 2;
    const QString name = argv[1];
    const bool loop = name == "5-drift";
    const bool astronaut = loop || name == "4-eva";
    if (!astronaut && name != "2-liftoff" && name != "3-horizon")
        return 2;
    QImage src("backgrounds/" + (loop ? QString("4-eva") : name) + ".png");
    if (src.size() != QSize(W, H))
        qFatal("Missing 7680x2160 wallpaper");
    src = src.convertToFormat(QImage::Format_RGB32);
    const auto glyphs = astronaut ? alphabet(src) : std::vector<Glyph>{};
    QImage frame(W, H, QImage::Format_RGB32);
    auto render = [&](int n) {
        if (!loop && n >= 64) {
            frame = src;
            return;
        }
        double t = loop ? n / 360. : std::clamp((n - 4) / 60., 0., 1.);
        if (astronaut)
            spacewalk(frame, glyphs, t, loop);
        else if (name == "2-liftoff")
            launch(frame, src, t);
        else
            eclipse(frame, src, t);
    };
    if (argc == 3) {
        if (!QDir().mkpath(argv[2]))
            return 1;
        for (int n : {0, 16, 32, 48, 63, 64, 71, 90, 180, 270, 359, 360}) {
            render(n);
            if (!frame.scaledToWidth(1440, Qt::SmoothTransformation)
                     .save(QString("%1/%2-%3.png").arg(argv[2], name).arg(n)))
                return 1;
        }
        if (frame != src)
            qFatal("Endpoint differs from the wallpaper");
        return 0;
    }
    for (int n = 0; n < (loop ? 360 : 72); ++n) {
        render(n);
        std::cout.write(reinterpret_cast<const char *>(frame.constBits()), frame.sizeInBytes());
        if (!std::cout)
            return 1;
    }
}
