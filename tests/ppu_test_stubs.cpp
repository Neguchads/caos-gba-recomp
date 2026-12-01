// Host-only test seam. Production builds link the actual GBA PPU.
extern "C" {
int g_ws_pillarbox = 0;
int g_ws_pillarbox_left = 0;
int g_ws_pillarbox_right = 0;
}
