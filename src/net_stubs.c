#include "serial_link.h"
#include "network_discovery.h"

#include <string.h>

struct GBContext;

static char g_peer_ip[1] = {0};
static char g_uuid[GB_LAN_UUID_LEN] = "00000000-0000-0000-0000-000000000000";
static char g_nickname[GB_LAN_NICKNAME_LEN] = "Player";
static uint16_t g_advertised_port = 8765;
static bool g_lan_enabled = false;

bool gb_serial_link_start_listen(uint16_t port) {
    (void)port;
    return false;
}

bool gb_serial_link_start_connect(const char* host, uint16_t port) {
    (void)host;
    (void)port;
    return false;
}

void gb_serial_link_shutdown(void) {
}

void gb_serial_link_init_from_env(void) {
}

bool gb_serial_link_is_active(void) {
    return false;
}

bool gb_serial_link_is_ready(void) {
    return false;
}

const char* gb_serial_link_peer_ip(void) {
    return g_peer_ip;
}

void gb_serial_link_on_serial_byte(struct GBContext* ctx, uint8_t outgoing) {
    (void)ctx;
    (void)outgoing;
}

void gb_serial_link_tick(struct GBContext* ctx) {
    (void)ctx;
}

void gb_lan_init(void) {
}

void gb_lan_shutdown(void) {
}

void gb_lan_set_enabled(bool enabled) {
    g_lan_enabled = enabled;
}

bool gb_lan_is_enabled(void) {
    return g_lan_enabled;
}

const char* gb_lan_self_uuid(void) {
    return g_uuid;
}

const char* gb_lan_self_nickname(void) {
    return g_nickname;
}

void gb_lan_set_self_nickname(const char* name) {
    if (!name) {
        return;
    }
    strncpy(g_nickname, name, sizeof(g_nickname) - 1);
    g_nickname[sizeof(g_nickname) - 1] = '\0';
}

void gb_lan_set_advertised_port(uint16_t port) {
    g_advertised_port = port;
}

uint16_t gb_lan_advertised_port(void) {
    return g_advertised_port;
}

size_t gb_lan_get_peers(GBLanPeer* out, size_t max) {
    (void)out;
    (void)max;
    return 0;
}

void gb_lan_set_prefs_hooks(const GBLanPrefsHooks* hooks) {
    (void)hooks;
}
