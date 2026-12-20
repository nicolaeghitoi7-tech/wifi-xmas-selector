// web_server.cpp
#include "web_server.h"
#include "pico/cyw43_arch.h"
#include "lwip/tcp.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

static WebCommand g_pending_cmd{};
static volatile bool g_cmd_dirty = false;

static const char* HTML_PAGE =
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/html; charset=utf-8\r\n"
    "Connection: close\r\n\r\n"
    "<!DOCTYPE html><html><head><meta name='viewport' content='width=device-width,initial-scale=1'>"
    "<title>Pico 2 W Xmas Box</title>"
    "<style>"
    "body{font-family:system-ui,sans-serif;background:#0f172a;color:#f8fafc;max-width:420px;margin:0 auto;padding:16px}"
    "h1{font-size:1.35rem;text-align:center;color:#fbbf24}"
    ".grid{display:grid;gap:10px;margin:14px 0}"
    "button{padding:14px;font-size:1rem;font-weight:600;border:0;border-radius:10px;cursor:pointer;color:#fff}"
    ".song{background:#16a34a}.pause{background:#d97706}.stop{background:#dc2626}.mode{background:#2563eb}"
    ".row2{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin:10px 0}"
    ".row3{display:grid;grid-template-columns:1fr 1fr 1fr;gap:8px}"
    "#st{text-align:center;font-size:.9rem;color:#94a3b8;margin-top:12px}"
    "</style></head><body>"
    "<h1>Holiday Music Box</h1>"
    "<div class='grid'>"
    "<button class='song' onclick=\"cmd('song=0','Playing: Jingle Bells')\">Jingle Bells</button>"
    "<button class='song' onclick=\"cmd('song=1','Playing: Merry Xmas')\">We Wish You a Merry Xmas</button>"
    "<button class='song' onclick=\"cmd('song=2','Playing: All I Want')\">All I Want for Christmas</button>"
    "<button class='song' onclick=\"cmd('song=3','Playing: Deck the Halls')\">Deck the Halls</button>"
    "</div>"
    "<div class='row2'>"
    "<button class='pause' onclick=\"cmd('pause=1','Toggled Pause / Resume')\">Pause / Resume</button>"
    "<button class='stop' onclick=\"cmd('stop=1','Stopped (Idle)')\">Stop</button>"
    "</div>"
    "<div class='row3'>"
    "<button class='mode' onclick=\"cmd('matrix=anim','Matrix: Animate')\">Animate</button>"
    "<button class='mode' onclick=\"cmd('matrix=static','Matrix: Static')\">Static</button>"
    "<button class='mode' onclick=\"cmd('matrix=off','Matrix: Off')\">Matrix Off</button>"
    "</div>"
    "<div class='grid'>"
    "<button class='mode' onclick=\"cmd('leds=toggle','Toggled LEDs')\">Toggle Holiday LEDs</button>"
    "</div>"
    "<div id='st'>Ready</div>"
    "<script>function cmd(q,m){fetch('/api?'+q).then(()=>{document.getElementById('st').textContent=m;});}</script>"
    "</body></html>";


static const char* API_OK =
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/plain\r\n"
    "Connection: close\r\n\r\nOK";

static err_t on_sent(void* arg, struct tcp_pcb* tpcb, u16_t len) {
    (void)arg; (void)len;
    tcp_sent(tpcb, nullptr);
    tcp_recv(tpcb, nullptr);
    tcp_close(tpcb);
    return ERR_OK;
}

static void parse_api_query(const char* req) {
    if (const char* p = std::strstr(req, "song=")) {
        g_pending_cmd.has_song = true;
        g_pending_cmd.song_index = std::atoi(p + 5);
        g_cmd_dirty = true;
    }
    if (std::strstr(req, "pause=1")) {
        g_pending_cmd.has_pause_toggle = true;
        g_cmd_dirty = true;
    }
    if (std::strstr(req, "stop=1")) {
        g_pending_cmd.has_stop = true;
        g_cmd_dirty = true;
    }
    if (std::strstr(req, "matrix=anim")) {
        g_pending_cmd.has_matrix_mode = true;
        g_pending_cmd.matrix_mode = MatrixMode::ANIMATE;
        g_cmd_dirty = true;
    } else if (std::strstr(req, "matrix=static")) {
        g_pending_cmd.has_matrix_mode = true;
        g_pending_cmd.matrix_mode = MatrixMode::STILL;
        g_cmd_dirty = true;
    } else if (std::strstr(req, "matrix=off")) {
        g_pending_cmd.has_matrix_mode = true;
        g_pending_cmd.matrix_mode = MatrixMode::OFF;
        g_cmd_dirty = true;
    }
    if (std::strstr(req, "leds=toggle")) {
        g_pending_cmd.has_led_toggle = true;
        g_cmd_dirty = true;
    }
}



static err_t on_recv(void* arg, struct tcp_pcb* tpcb, struct pbuf* p, err_t err) {
    (void)arg;
    if (!p || err != ERR_OK) {
        if (p) pbuf_free(p);
        tcp_close(tpcb);
        return ERR_OK;
    }

    char buf[256] = {};
    size_t copy_len = p->tot_len < sizeof(buf) - 1 ? p->tot_len : sizeof(buf) - 1;
    pbuf_copy_partial(p, buf, copy_len, 0);
    tcp_recved(tpcb, p->tot_len);
    pbuf_free(p);

    const char* resp = HTML_PAGE;
    if (std::strncmp(buf, "GET /api?", 9) == 0) {
        parse_api_query(buf);
        resp = API_OK;
    }

    tcp_sent(tpcb, on_sent);
    tcp_write(tpcb, resp, static_cast<u16_t>(std::strlen(resp)), TCP_WRITE_FLAG_COPY);
    tcp_output(tpcb);
    return ERR_OK;
}

static err_t on_accept(void* arg, struct tcp_pcb* client_pcb, err_t err) {
    (void)arg;
    if (err != ERR_OK || !client_pcb) return ERR_VAL;
    tcp_recv(client_pcb, on_recv);
    return ERR_OK;
}

bool WebServer::start(uint16_t port) {
    cyw43_arch_lwip_begin();
    struct tcp_pcb* pcb = tcp_new_ip_type(IPADDR_TYPE_ANY);
    if (!pcb) {
        cyw43_arch_lwip_end();
        return false;
    }
    if (tcp_bind(pcb, IP_ANY_TYPE, port) != ERR_OK) {
        tcp_close(pcb);
        cyw43_arch_lwip_end();
        return false;
    }
    struct tcp_pcb* listen_pcb = tcp_listen_with_backlog(pcb, 4);
    if (!listen_pcb) {
        tcp_close(pcb);
        cyw43_arch_lwip_end();
        return false;
    }
    tcp_accept(listen_pcb, on_accept);
    cyw43_arch_lwip_end();
    return true;
}

bool WebServer::pollCommand(WebCommand& out) {
    if (!g_cmd_dirty) return false;
    cyw43_arch_lwip_begin();
    out = g_pending_cmd;
    g_pending_cmd = WebCommand{};
    g_cmd_dirty = false;
    cyw43_arch_lwip_end();
    return true;
}
