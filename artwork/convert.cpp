// Compile the four illustrated masters into indexed PNGs for Omarchy.
#include <QImage>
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

// A 16:9 screen sees the middle half. Fit the outer wings separately
// so neither the planet nor the crescent is stretched on a 32:9 screen.
QImage frame(const QString &name, int height = 720, int shift = 0) {
    QImage src("artwork/" + name + ".png");
    if (src.size() != QSize(2172, 724))
        qFatal("Missing or unexpected master: %s", qPrintable(name));
    QImage out(2560, 720, QImage::Format_RGB32);
    out.fill(ink);
    const int first = (src.width() - qRound(1280. * src.height() / height)) / 2 + shift;
    const int last = src.width() - first + 2 * shift;
    auto fit = [&](int left, int right, int start, int width) {
        auto tile = src.copy(left, 0, right - left, src.height())
                        .scaled(width, height, Qt::IgnoreAspectRatio, Qt::SmoothTransformation)
                        .convertToFormat(QImage::Format_RGB32);
        for (int y = 0; y < height; ++y)
            std::copy_n(tile.constScanLine(y), 4 * width,
                        out.scanLine(y + (720 - height) / 2) + 4 * start);
    };
    // Keep the moons round. Horizon has dark sky on both edges.
    const bool space = name == "horizon";
    const int left = space ? qRound(first * height / 724.) : 640;
    const int right = space ? qRound((src.width() - last) * height / 724.) : 640;
    fit(0, first, 640 - left, left);
    fit(first, last, 640, 1280);
    fit(last, src.width(), 1920, right);
    return out;
}

void save(const QImage &img, const QString &path) {
    if (!img.save(path))
        qFatal("Cannot write %s", qPrintable(path));
    std::cerr << path.toStdString() << "  " << img.width() << "x" << img.height() << "  "
              << img.colorCount() << " palette entries\n";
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

QImage indexArt(const QImage &src, bool mono = false) {
    QImage rgb = src.scaledToHeight(mono ? 540 : 360, Qt::SmoothTransformation);
    QImage out(rgb.size(), QImage::Format_Indexed8);
    out.setColorTable(mono ? Palette{ink, mint} : dusk);
    for (int y = 0; y < rgb.height(); ++y) {
        auto row = out.scanLine(y);
        for (int x = 0; x < rgb.width(); ++x) {
            QRgb c = rgb.pixel(x, y);
            double t = bayer(x, y);
            row[x] = mono ? (qGreen(c) - 9 > 224 * t) : pixel(c, t);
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

void publish(const QImage &img, const QString &name) {
    save(scale(img, 7680, 2160), "backgrounds/" + name + ".png");
    save(img, "docs/" + name + ".png");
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

void writeAscii(const QImage &cells, const char *path, QImage *img = nullptr) {
    std::ofstream text(path);
    text.exceptions(std::ios::badbit | std::ios::failbit);
    int lastWritten = -1;
    for (int y = 0; y < cells.height(); ++y) {
        string row;
        for (int x = 0; x < cells.width(); ++x) {
            QRgb c = cells.pixel(x, y);
            constexpr char ramp[] = " .:-+x=o*%#@8M";
            int peak = std::max({qRed(c), qGreen(c), qBlue(c)});
            int level = (peak + qGray(c)) / 2;
            char ch = ramp[clamp((level - 14) / 17, 0, int(sizeof(ramp)) - 2)];
            row += ch;
            if (!img || ch == ' ')
                continue;
            const auto &glyph = dots.at(ch);
            int color = std::max(1, nearest(c, phosphors));
            for (int j = 0; j < 7; ++j)
                for (int i = 0; i < 5; ++i)
                    if (glyph[j] & (16 >> i))
                        img->setPixel(x * 6 + 2 + i, y * 10 + 1 + j, color);
        }
        auto end = row.find_last_not_of(' ');
        if (end != string::npos) {
            text << string(y - lastWritten - 1, '\n') << row.substr(0, end + 1) << '\n';
            lastWritten = y;
        }
    }
}

void eva() {
    const auto source = frame("eva");
    const auto cells = source.scaled(426, 72, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    QImage img(2560, 720, QImage::Format_Indexed8);
    img.setColorTable(phosphors);
    img.fill(0);
    writeAscii(cells, "artwork/eva.txt", &img);
    publish(img, "4-eva");

    // Export a smaller crop for a real 80-column terminal and screensaver.
    auto small =
        source.copy(660, 0, 1200, 720).scaled(80, 24, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    writeAscii(small, "extras/branding/eva.txt");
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
    QImage frame(relay.size(), QImage::Format_RGB32);
    for (int n = 0; n < 72; ++n) {
        const double t = clamp((n - 5) / 58., 0., 1.);
        const double radius = 830 * t * (1.55 - .55 * t) - 50;
        for (int y = 0; y < frame.height(); ++y) {
            auto row = reinterpret_cast<QRgb *>(frame.scanLine(y));
            for (int x = 0; x < frame.width(); ++x) {
                QRgb c = relay.pixel(x, y);
                double order = bayer(x, y);
                double distance = std::hypot(x - 722., y - 136.) - radius;
                double light = clamp((qGray(c) - 13) / 220., 0., 1.);
                QRgb mono = light > order ? mint : ink;
                if (distance < 32 * order - 16)
                    row[x] = c;
                else if (std::abs(distance - 16) < 12 * order && light > 0)
                    row[x] = 0xffffe6b3;
                else
                    row[x] = mono;
            }
        }
        std::cout.write(reinterpret_cast<const char *>(frame.constBits()), frame.sizeInBytes());
    }
}

int main(int argc, char **argv) {
    auto relay = indexArt(frame("relay", 720, -18));
    if (argc == 2 && string(argv[1]) == "intro") {
        intro(relay);
        return std::cout.good() ? 0 : 1;
    }
    auto liftoff = indexArt(frame("liftoff"));
    auto horizon = indexArt(frame("horizon", 664, -13), true);
    publish(relay, "1-relay");
    publish(liftoff, "2-liftoff");
    publish(horizon, "3-horizon");
    eva();
    cover(liftoff);
}
