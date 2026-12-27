// Compile the master illustrations directly onto each display grid.
#include "scenes.h"
#include <QDir>
#include <QImage>
#include <QRegularExpression>
#include <algorithm>
#include <array>
#include <climits>
#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <string>

using Palette = QList<QRgb>;
using std::clamp;
using std::string;

const Palette dusk = {
    0xff0a0b20, 0xff171643, 0xff272365, 0xff393082, 0xff594297, 0xff8456b1, 0xffae75cb, 0xffdcaafd,
    0xff302455, 0xff953368, 0xffd13a5b, 0xffff5b52, 0xffff834f, 0xffffab60, 0xffffcc83, 0xffffe6b3,
    0xfffff9ee, 0xff172653, 0xff293c78, 0xff415d98, 0xff558ead, 0xff75caca, 0xff8ea6ff, 0xff65f5d4,
};
constexpr QRgb ink = 0xff06071a, mint = 0xff65f5d4;

void save(const QImage &img, const QString &path) {
    if (!img.save(path))
        qFatal("Cannot write %s", qPrintable(path));
    std::cerr << path.toStdString() << "  " << img.width() << "x" << img.height();
    if (img.colorCount())
        std::cerr << "  " << img.colorCount() << " palette entries";
    std::cerr << '\n';
}

double bayer(int x, int y) {
    static constexpr int matrix[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};
    return (matrix[y % 4][x % 4] + 0.5) / 16.;
}

struct Delta {
    int r, g, b;
    int dot(Delta d) const { return 2 * r * d.r + 3 * g * d.g + b * d.b; }
    int norm() const { return dot(*this); }
};

Delta delta(QRgb a, QRgb b) {
    return {qRed(a) - qRed(b), qGreen(a) - qGreen(b), qBlue(a) - qBlue(b)};
}

int nearest(QRgb color, const Palette &palette) {
    int match = 0, best = INT_MAX;
    for (int i = 0; i < palette.size(); ++i) {
        int d = delta(color, palette[i]).norm();
        if (d < best) {
            match = i;
            best = d;
        }
    }
    return match;
}

// Project the quantization error onto each candidate color pair.
// Penalize large jumps to keep transitions local and flat areas quiet.
int pixel(QRgb color, double threshold) {
    if (qGray(color) < 20)
        return 0;
    const int base = nearest(color, dusk);
    Delta error = delta(color, dusk[base]);
    int result = base;
    double best = 0;
    for (int i = 0; i < dusk.size(); ++i) {
        if (i == base)
            continue;
        Delta step = delta(dusk[i], dusk[base]);
        double ratio = double(error.dot(step)) / step.norm();
        double gain = (ratio - .13) * ratio * step.norm();
        if (ratio > .13 && gain > best) {
            best = gain;
            result = threshold < (ratio - .13) / .74 ? i : base;
        }
    }
    return result;
}

// Boost the narrow lines of the telescope and the rings before quantizing.
// The sign and amplitude are shared across channels to avoid colored halos.
QRgb sharpen(QRgb c, int neighbors) {
    const int d = clamp((4 * qGray(c) - neighbors) / 6, -24, 24);
    return qRgb(clamp(qRed(c) + d, 0, 255), clamp(qGreen(c) + d, 0, 255), clamp(qBlue(c) + d, 0, 255));
}

int separate(QRgb c, double threshold) {
    // Separate the warm planet and rings from the cold dust and shadows.
    double luma = (qRed(c) * .56 + qGreen(c) * .36 + qBlue(c) * .08);
    double value = std::max(0., (luma - 28) / 215.);
    return value * (1.35 - .35 * value) > threshold;
}

QImage indexArt(const QImage &rgb, bool mono = false) {
    QImage out(rgb.size(), QImage::Format_Indexed8);
    out.setColorTable(mono ? Palette{ink, mint} : dusk);
    const int w = out.width(), h = out.height(), pitch = out.bytesPerLine();
    auto data = out.bits();
    const int r = clamp(std::min(w, h) / 1050, 1, 3);
#pragma omp parallel for schedule(dynamic, 8)
    for (int y = 0; y < h; ++y) {
        auto row = data + y * pitch;
        auto src = reinterpret_cast<const QRgb *>(rgb.constScanLine(y));
        auto up = reinterpret_cast<const QRgb *>(rgb.constScanLine(std::max(y - r, 0)));
        auto down = reinterpret_cast<const QRgb *>(rgb.constScanLine(std::min(y + r, h - 1)));
        for (int x = 0; x < w; ++x) {
            QRgb c = src[x];
            if (qGray(c) < 17) {
                row[x] = 0;
                continue;
            }
            auto sharp = sharpen(c, qGray(up[x]) + qGray(down[x]) + qGray(src[std::max(x - r, 0)]) +
                                        qGray(src[std::min(x + r, w - 1)]));
            double t = bayer(x, y);
            row[x] = mono ? separate(sharp, t) : pixel(sharp, t);
        }
    }
    return out;
}

QImage scale(const QImage &img, int w, int h) {
    auto scaled = img.scaled(w, h, Qt::IgnoreAspectRatio, Qt::FastTransformation);
    // Qt adds an unused transparent entry during a nearest-neighbor transform.
    scaled.setColorTable(img.colorTable());
    return scaled;
}

// A 5x7 dot font inside a 6x10 cell. Each row is a five-bit mask.
// Keeping the shapes here makes the wallpaper independent of installed fonts.
const std::map<char, std::array<int, 7>> dots = {
    {' ', {0, 0, 0, 0, 0, 0, 0}},        {'.', {0, 0, 0, 0, 0, 12, 12}},
    {':', {0, 12, 12, 0, 12, 12, 0}},    {'-', {0, 0, 0, 31, 0, 0, 0}},
    {'+', {0, 4, 4, 31, 4, 4, 0}},       {'*', {0, 17, 10, 31, 10, 17, 0}},
    {'=', {0, 0, 31, 0, 31, 0, 0}},      {'x', {0, 0, 17, 10, 4, 10, 17}},
    {'o', {0, 0, 14, 17, 17, 17, 14}},   {'%', {25, 25, 2, 4, 8, 19, 19}},
    {'#', {10, 10, 31, 10, 31, 10, 10}}, {'8', {14, 27, 27, 14, 27, 27, 14}},
    {'@', {14, 17, 23, 21, 23, 16, 15}}, {'M', {17, 27, 31, 31, 27, 27, 27}},
};

const Palette phosphors = {ink,        0xff484897, 0xff6a69c3, 0xff8ea6ff, 0xffbabefe, 0xffe6d5f7,
                           0xfffff4d7, 0xffec6a3b, 0xffff9957, 0xffffcd69, 0xff65f5d4};

// Taller displays use an independently drawn 7x11 face on a 9x14 grid.
// The visor, gloves and cable get more samples while the letters stay legible.
const std::map<char, std::array<int, 11>> tall = {
    {'.', {0, 0, 0, 0, 0, 0, 0, 0, 28, 28, 28}},
    {':', {0, 0, 28, 28, 28, 0, 0, 28, 28, 28, 0}},
    {'-', {0, 0, 0, 0, 0, 127, 127, 0, 0, 0, 0}},
    {'+', {0, 0, 8, 8, 8, 127, 127, 8, 8, 8, 0}},
    {'x', {0, 0, 0, 99, 119, 62, 28, 28, 62, 119, 99}},
    {'=', {0, 0, 0, 127, 127, 0, 0, 127, 127, 0, 0}},
    {'o', {0, 0, 0, 62, 127, 99, 99, 99, 99, 127, 62}},
    {'*', {0, 8, 107, 62, 28, 127, 28, 62, 107, 8, 0}},
    {'%', {98, 103, 103, 14, 28, 28, 56, 112, 115, 115, 35}},
    {'#', {54, 54, 54, 127, 127, 54, 127, 127, 54, 54, 54}},
    {'@', {62, 127, 99, 111, 107, 107, 107, 111, 96, 127, 62}},
    {'8', {62, 127, 99, 99, 127, 62, 127, 99, 99, 127, 62}},
    {'M', {99, 99, 119, 119, 127, 127, 107, 107, 99, 99, 99}},
};

QImage eva(QSize size, bool exportText) {
    bool large = std::min(size.width(), size.height()) >= 1600;
    int cw = large ? 9 : 6, ch = large ? 14 : 10;
    const auto cells = scenes::spacewalk(QSize(size.width() / cw, size.height() / ch), size);
    QImage img(size, QImage::Format_Indexed8);
    img.setColorTable(phosphors);
    img.fill(0);
    int left = (size.width() - cw * cells.width()) / 2;
    int top = (size.height() - ch * cells.height()) / 2 + 1;
    std::ofstream text;
    if (exportText) {
        text.exceptions(std::ios::badbit | std::ios::failbit);
        text.open("artwork/eva.txt");
    }
    int lastWritten = -1;
    for (int y = 0; y < cells.height(); ++y) {
        string row;
        for (int x = 0; x < cells.width(); ++x) {
            QRgb c = cells.pixel(x, y);
            constexpr char ramp[] = " .:-+x=o*%#@8M";
            int peak = std::max({qRed(c), qGreen(c), qBlue(c)});
            int level = (peak + qGray(c)) / 2;
            char symbol = ramp[clamp((level - 14) / 15, 0, int(sizeof(ramp)) - 2)];
            row += symbol;
            if (symbol == ' ')
                continue;
            int color = std::max(1, nearest(c, phosphors));
            auto glyph = large ? tall.at(symbol).data() : dots.at(symbol).data();
            int width = large ? 7 : 5, height = large ? 11 : 7;
            for (int j = 0; j < height; ++j) {
                auto pixels = img.scanLine(top + y * ch + j) + left + x * cw;
                for (int i = 0; i < width; ++i)
                    if (glyph[j] & (1 << (width - i - 1)))
                        pixels[i] = color;
            }
        }
        auto end = row.find_last_not_of(' ');
        if (exportText && end != string::npos) {
            text << string(y - lastWritten - 1, '\n') << row.substr(0, end + 1) << '\n';
            lastWritten = y;
        }
    }
    return img;
}

// Seven-column display capitals shared by the picker and the text logo.
// Each byte is one row, leftmost pixel at bit 6.
const std::map<char, std::array<int, 7>> title = {
    {'S', {0x3f, 0x60, 0x60, 0x3e, 0x03, 0x03, 0x7e}},
    {'P', {0x7e, 0x63, 0x63, 0x7e, 0x60, 0x60, 0x60}},
    {'A', {0x1c, 0x36, 0x63, 0x63, 0x7f, 0x63, 0x63}},
    {'C', {0x3e, 0x63, 0x60, 0x60, 0x60, 0x63, 0x3e}},
    {'E', {0x7f, 0x60, 0x60, 0x7e, 0x60, 0x60, 0x7f}},
    {'D', {0x7c, 0x66, 0x63, 0x63, 0x63, 0x66, 0x7c}},
    {'O', {0x3e, 0x63, 0x63, 0x63, 0x63, 0x63, 0x3e}},
    {'K', {0x63, 0x66, 0x6c, 0x78, 0x6c, 0x66, 0x63}},
    {'8', {0x3e, 0x63, 0x63, 0x3e, 0x63, 0x63, 0x3e}},
    {'B', {0x7e, 0x63, 0x63, 0x7e, 0x63, 0x63, 0x7e}},
    {'I', {0x3f, 0x0c, 0x0c, 0x0c, 0x0c, 0x0c, 0x3f}},
    {'T', {0x7e, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18}},
    {'M', {0x63, 0x77, 0x7f, 0x6b, 0x63, 0x63, 0x63}},
    {'R', {0x7e, 0x63, 0x63, 0x7e, 0x6c, 0x66, 0x63}},
    {'H', {0x63, 0x63, 0x63, 0x7f, 0x63, 0x63, 0x63}},
    {'Y', {0x63, 0x63, 0x36, 0x1c, 0x18, 0x18, 0x18}},
};

string lettering(const string &word, int row, int tracking = 1) {
    string line;
    for (char c : word) {
        if (!line.empty())
            line += string(tracking, ' ');
        for (int i = 6; i >= 0; --i)
            line += title.at(c)[row] & (1 << i) ? '#' : ' ';
    }
    return line;
}

void cover(const QImage &liftoff) {
    // Shift the 16:9 crop to leave room for the label beside the rocket.
    auto img = scale(liftoff.copy(250, 0, 640, 360), 512, 288);
    auto block = [&](int x, int y, int w, int h, int color) {
        for (int yy = y; yy < y + h; ++yy)
            std::fill_n(img.scanLine(yy) + x, w, color);
    };
    auto print = [&](int x, int y, string word, int size, int gap, std::array<int, 7> colors) {
        for (int shadow : {1, 0}) {
            for (int j = 0; j < 7; ++j) {
                auto row = lettering(word, j, gap);
                for (size_t i = 0; i < row.size(); ++i)
                    if (row[i] == '#')
                        block(x + i * size + shadow, y + (j + shadow) * size, size, size,
                              shadow ? 3 : colors[j]);
            }
        }
    };
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 8; ++j)
            block(54 + i * 8 - j / 2, 44 + j, 5, 1, 11 + i * 2);
    print(85, 44, "OMARCHY", 1, 3, {15, 15, 15, 15, 15, 15, 15});
    print(50, 66, "SPACEDOCK", 4, 1, {16, 16, 15, 15, 14, 13, 12});
    print(50, 108, "8BIT", 3, 1, {23, 23, 23, 23, 23, 21, 21});
    int x = 161;
    for (int color : {11, 12, 14, 23, 22, 6, 7, 16}) {
        for (int j = 0; j < 10; ++j)
            block(x - j / 2, 114 + j, 8, 1, color);
        x += 11;
    }
    save(scale(img, 1536, 864), "preview.png");

    std::ofstream logo("extras/branding/spacedock.txt");
    logo.exceptions(std::ios::badbit | std::ios::failbit);
    logo << "       +                       .              .                 *\n"
         << " .               *                                  +                 .\n\n";
    for (int j = 0; j < 7; ++j) {
        auto row = lettering("SPACEDOCK", j);
        logo << row.substr(0, row.find_last_not_of(' ') + 1) << '\n';
    }
    logo << "\n  +            .       .---  8 B I T  ---.              *          +\n";
}

// The dish's red feed beacon is the origin of the full-color reveal.
// The leading edge lights up just before the dither gives way to full color.
void intro(const QImage &relay) {
    // The aligned lamp at (3165, 1027) on the center plate, projected onto
    // the 7680 x 2160 intro. Keep the pulse concentric with the red light.
    constexpr QPoint beacon(4359, 805);
    QImage frame(relay.size(), QImage::Format_RGB32);
    auto palette = relay.colorTable();
    const auto colors = palette.constData();
    auto data = frame.bits();
    const int stride = frame.bytesPerLine();
    const double scale = relay.height() / 1440.;
    for (int n = 0; n < 72; ++n) {
        const double t = clamp((n - 5) / 58., 0., 1.);
        const double radius = (3400 * t * (1.55 - .55 * t) - 200) * scale;
#pragma omp parallel for
        for (int y = 0; y < frame.height(); ++y) {
            auto row = reinterpret_cast<QRgb *>(data + y * stride);
            auto src = relay.constScanLine(y);
            double dy = y - beacon.y();
            for (int x = 0; x < frame.width(); ++x) {
                QRgb c = colors[src[x]];
                double order = bayer(x, y);
                double dx = x - beacon.x();
                double distance = (std::sqrt(dx * dx + dy * dy) - radius) / scale;
                double light = clamp((qGray(c) - 13) / 220., 0., 1.);
                QRgb mono = light > order ? mint : ink;
                if (distance < 128 * order - 64)
                    row[x] = c;
                else if (std::abs(distance - 64) < 48 * order && light > 0)
                    row[x] = 0xffffe6b3;
                else
                    row[x] = mono;
            }
        }
        std::cout.write(reinterpret_cast<const char *>(frame.constBits()), frame.sizeInBytes());
    }
}

int main(int argc, char **argv) {
    if (argc == 2 && string(argv[1]) == "intro") {
        intro(indexArt(scenes::landscape(QSize(7680, 2160), true)));
        return std::cout.good() ? 0 : 1;
    }
    if (argc != 3)
        qFatal("Expected WIDTHxHEIGHT OUTPUT_DIRECTORY");
    QString label = argv[1], dir = argv[2];
    auto match = QRegularExpression("^([0-9]{3,4})x([0-9]{3,4})$").match(label);
    QSize size(match.captured(1).toInt(), match.captured(2).toInt());
    double aspect = double(size.width()) / size.height();
    if (!match.hasMatch() || std::min(size.width(), size.height()) < 720 ||
        std::max(size.width(), size.height()) > 8192 ||
        !((aspect >= 1.333 && aspect <= 32. / 9) || std::abs(aspect - 9. / 16) < .001)) {
        std::cerr << "Use a landscape display (4:3 to 32:9) or 9:16, 720 to 8192 pixels per side.\n";
        return 2;
    }
    const bool mainSet = (dir == "backgrounds");
    if (!QDir().mkpath(dir))
        qFatal("Cannot create output directory");
    auto publish = [&](const QImage &image, const QString &name) {
        save(image, dir + "/" + name + ".png");
        if (mainSet)
            save(image.scaledToWidth(1920, Qt::SmoothTransformation), "docs/" + name + ".png");
    };
    publish(indexArt(scenes::landscape(size, true)), "1-relay");
    publish(indexArt(scenes::landscape(size, false)), "2-liftoff");
    publish(indexArt(scenes::orbit(size), true), "3-horizon");
    publish(eva(size, mainSet), "4-eva");
    if (mainSet)
        cover(indexArt(scenes::landscape(QSize(1280, 360), false)));
}
