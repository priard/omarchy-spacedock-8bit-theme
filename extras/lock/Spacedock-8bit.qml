import "../plugins/io.github.sirjul1337.lock-explorer/designs"

// Lock Explorer supplies the resolved wallpaper path, the player and the
// authentication UI. Only choose from the four installed, silent clips.
ClipDesign {
    clipName: {
        switch (backgroundPath.split("/").pop()) {
        case "2-liftoff.png": return "spacedock-8bit-2-liftoff.mp4"
        case "3-horizon.png": return "spacedock-8bit-3-horizon.mp4"
        case "4-eva.png":
        case "5-drift.mp4": return "spacedock-8bit-4-eva.mp4"
        default: return "spacedock-8bit-1-relay.mp4"
        }
    }
}
