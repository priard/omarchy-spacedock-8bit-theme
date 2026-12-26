#pragma once

#include <QImage>
#include <QPainter>
#include <algorithm>
#include <cmath>

namespace scenes {

inline QImage load(const QString &name) {
    QString path = "artwork/" + name;
    QImage img(path);
    if (img.isNull())
        qFatal("Cannot read %s (check the Qt image format plugins)", qPrintable(path));
    return img.convertToFormat(QImage::Format_RGB32);
}

inline QImage resized(const QImage &src, QSize size) {
    return src.scaled(size, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
}

inline double smooth(double t) {
    t = std::clamp(t, 0., 1.);
    return t * t * (3 - 2 * t);
}

inline QRgb blend(QRgb a, QRgb b, double t) {
    auto mix = [t](int x, int y) { return qRound(std::lerp(double(x), double(y), t)); };
    return qRgb(mix(qRed(a), qRed(b)), mix(qGreen(a), qGreen(b)), mix(qBlue(a), qBlue(b)));
}

// The ridge at the right edge continues at the left of the panorama.
// Split that painting out in the valley, away from the dishes and the spire.
// All coordinates are in units of frame height so each size gets a fresh pass.
inline QImage landscape(QSize size, bool relay) {
    const QString name = relay ? "relay" : "liftoff";
    const int w = size.width(), h = size.height();
    if (w < h)
        return resized(load("detail/" + name + "-portrait.webp"), size);

    const double aspect = double(w) / h;
    const auto middle = load("detail/" + name + ".webp");
    const auto rim = load("detail/" + name + "-rim.webp");
    const auto sky = load(name + ".png");
    const double zoom = relay ? std::min({1., .89 + .12 * (aspect - 1.6), aspect / 1.78}) : 1.;
    const int height = qRound(h * zoom);
    const int width = qRound(double(middle.width()) * height / middle.height());
    // On laptops give the dish some headroom. Keep the rocket to the right,
    // allowing room for a terminal on the left even on a 4:3 screen.
    const double offset = relay ? .023 : std::clamp(.17 * (aspect - .6), .12, .255);
    const int left = qRound((w - width) / 2. + h * offset);
    const int right = left + width;
    const int y0 = h - height;

    QImage out(size, QImage::Format_RGB32);
    out.fill(0xff0a0b20);
    const int overlap = qRound(height * .15);
    const int half = qRound(16. / 9 * h);
    const int split = relay ? 2220 : 1474;
    // Register the orange horizon lines of the two plates.
    const int rimHeight = qRound(height * (relay ? (919. - 738) / (919.) * 724 / (724 - 503)
                                                 : (1108. - 850) / 1108 * 724 / (724 - 469)));
    auto wing = [&](bool west, int from, int to, int start, int end) {
        if (to <= 0 || from >= w)
            return;
        const int sw = relay ? 390 : (west ? 800 : 400);
        const auto stars = sky.copy(west ? 0 : sky.width() - sw, 0, sw, 290);
        const auto side = rim.copy(start, 0, end - start, rim.height());
        QPainter p(&out);
        p.drawImage(from, y0,
                    resized(stars, QSize(to - from,
                                         std::max(height * 2 / 5, qRound(290. * (to - from) / sw)))));
        p.drawImage(from, h - rimHeight, resized(side, QSize(to - from, rimHeight)));
    };
    wing(true, w / 2 - half, left + overlap, split, rim.width());
    wing(false, right - overlap, w / 2 + half, 0, split);
    const QImage center = resized(middle, QSize(width, height));
    for (int y = 0; y < height; ++y) {
        // Feather the open sky gradually. Keep structures and ridges crisp.
        const double band =
            smooth((double(y) / height - .48) / .12) * smooth((.76 - double(y) / height) / .10);
        const double fade = std::lerp(height * .056, double(overlap), band);
        const auto *src = reinterpret_cast<const QRgb *>(center.constScanLine(y));
        auto *dst = reinterpret_cast<QRgb *>(out.scanLine(y0 + y));
        for (int x = std::max(0, left); x < std::min(w, right); ++x) {
            int edge = std::min(x - left, right - 1 - x);
            dst[x] = edge < fade ? blend(dst[x], src[x - left], smooth(edge / fade)) : src[x - left];
        }
    }
    return out;
}

// Project the original full 7680 x 2160 rendering onto the display before
// separating the two inks. Rotate the orbital plane for portrait monitors.
inline QImage orbit(QSize size) {
    const auto source = load("detail/horizon.webp");
    const double w = size.width(), h = size.height();
    const double scale = w < h ? w / 2160. : std::min(h / 2160., w / 3550.);
    QImage out(size, QImage::Format_RGB32);
    out.fill(0xff06071a);
    QPainter p(&out);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.translate(w / 2, h / 2);
    if (w < h)
        p.rotate(-90);
    p.scale(scale, scale);
    p.drawImage(-source.width() / 2, -source.height() / 2, source);
    p.end();
    // Let faint dust disappear into the sky at the top and bottom of 4:3.
    const int pad = qRound((h - source.height() * scale) / 2);
    if (w >= h && pad > 0) {
        int feather = qRound(h * .08);
        for (int y = 0; y < feather; ++y) {
            double t = smooth(double(y) / feather);
            for (int line : {pad + y, out.height() - pad - y - 1}) {
                auto row = reinterpret_cast<QRgb *>(out.scanLine(line));
                for (int x = 0; x < out.width(); ++x)
                    row[x] = blend(0xff06071a, row[x], t);
            }
        }
    }
    return out;
}

// Choose the crop in illustration space. Small portraits need room for
// the glint past the glove and both boots. Never squeeze the helmet.
inline QImage spacewalk(QSize grid, QSize size) {
    const auto suit = load("eva.png");
    const double ratio = double(size.width()) / size.height();
    const int h = ratio < 1 ? qRound(720 / ratio) : suit.height();
    const int w = qRound(h * ratio);
    const int x = ratio < 1 ? 967 : qRound(983 + 98 * std::clamp((ratio - 1.6) / 1.95, 0., 1.));
    const int left = x - w / 2;
    QImage out(w, h, QImage::Format_RGB32);
    out.fill(0xff06071a);
    QPainter p(&out);
    const int top = (h - suit.height()) / 2;
    // Only the empty sky and the trailing end of the tether extend past 3:1.
    const int end = left + w;
    const int margin = std::max({0, -left, end - suit.width()});
    const int cut = 380;
    if (margin > 0) {
        p.drawImage(0, top, resized(suit.copy(0, 0, cut, h), QSize(cut - left, h)));
        p.drawImage(cut - left, top, suit.copy(cut, 0, suit.width() - 2 * cut, h));
        p.drawImage(
            suit.width() - cut - left, top,
            resized(suit.copy(suit.width() - cut, 0, cut, h), QSize(end - suit.width() + cut, h)));
    } else {
        p.drawImage(-left, top, suit);
    }
    p.end();
    return resized(out, grid);
}
} // namespace scenes
