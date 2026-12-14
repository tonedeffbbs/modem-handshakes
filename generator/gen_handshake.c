/* gen_handshake: two libv90modem modems (one calling, one answering) joined
 * back to back on a 4-wire line, as in the library's examples/call_loop.c,
 * with every sample on the line written to WAV. Only the public API is used.
 *
 *   gen_handshake PROFILE OUTBASE
 *
 * Writes OUTBASE.stereo.wav (left = calling modem's transmit, right =
 * answering modem's transmit) and OUTBASE.wav (both mixed: what a modem's
 * speaker on that line would carry), 8000 Hz, 16-bit, and prints a log.
 * Exit 0 only when the call reached data mode and a line of text crossed
 * both ways. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "v90modem.h"

typedef struct {
    const char *name;
    unsigned cl_mods, an_mods;
    uint32_t cl_opts, an_opts;
    int cap;                 /* rate ceiling both ways at both ends, 0 none */
    int legacy;              /* v90m_set_legacy on both ends, or -1 */
    int v32_uncoded;
    const char *what;
} profile_t;

#define ALL_AN (V90M_MOD_V21 | V90M_MOD_V22 | V90M_MOD_V32BIS | V90M_MOD_V34 | V90M_MOD_V90 | V90M_MOD_V92)

static const profile_t profiles[] = {
    { "bell103",  V90M_MOD_BELL103, V90M_MOD_V22 | V90M_MOD_BELL212A | V90M_MOD_BELL103, 0, V90M_OPT_NO_V8, 0, -1, 0, "Bell 103, 300 bit/s FSK, caller hears the 2225 Hz Bell answer tone" },
    { "v21",      V90M_MOD_V21, V90M_MOD_V21, 0, V90M_OPT_NO_V8, 0, -1, 0, "ITU-T V.21, 300 bit/s FSK, answerer without V.8 (plain ANS)" },
    { "bell212a", V90M_MOD_BELL212A, V90M_MOD_V22 | V90M_MOD_BELL212A, 0, V90M_OPT_NO_V8, 0, V90M_CONN_BELL212A, 0, "Bell 212A, 1200 bit/s, 2225 Hz Bell answer tone" },
    { "v22",      V90M_MOD_V22, V90M_MOD_V22, 0, V90M_OPT_NO_V8, 0, V90M_CONN_V22, 0, "ITU-T V.22, 1200 bit/s, forced V.22 without bis" },
    { "v22bis",   V90M_MOD_V22, V90M_MOD_V22, 0, V90M_OPT_NO_V8, 0, -1, 0, "ITU-T V.22bis, 2400 bit/s, answerer without V.8" },
    { "v32",      V90M_MOD_V32BIS, V90M_MOD_V32BIS, 0, V90M_OPT_NO_V8, 9600, V90M_CONN_V32, 0, "ITU-T V.32, 9600 bit/s, forced V.32 without bis" },
    { "v32bis",   V90M_MOD_V32BIS, V90M_MOD_V32BIS, 0, V90M_OPT_NO_V8, 0, -1, 0, "ITU-T V.32bis, 14400 bit/s, answerer without V.8" },
    { "v34_28800",V90M_MOD_V34, V90M_MOD_V34 | V90M_MOD_V22 | V90M_MOD_V21, 0, 0, 28800, -1, 0, "ITU-T V.34 capped at 28800 bit/s, V.8 start" },
    { "v34_33600",V90M_MOD_V34, V90M_MOD_V34 | V90M_MOD_V22 | V90M_MOD_V21, 0, 0, 0, -1, 0, "ITU-T V.34, up to 33600 bit/s, V.8 start" },
    { "v90",      V90M_MOD_V90 | V90M_MOD_V34, ALL_AN & ~V90M_MOD_V92, 0, 0, 0, -1, 0, "ITU-T V.90, PCM downstream, V.34 upstream" },
    { "v92",      V90M_MOD_V92 | V90M_MOD_V90 | V90M_MOD_V34, ALL_AN, 0, 0, 0, -1, 0, "ITU-T V.92, PCM both ways" },
};

static const char *const end_name[] = { "none", "start-up failed", "line lost", "far end cleared down", "we cleared down",
                                        "no answer tone", "no JM", "nothing in common", "retrain failed" };

typedef struct { const char *who; v90m_t *m; v90m_async_t *a; char got[64]; size_t n; long *k; } end_t;

static int  get_bit(void *u) { return v90m_async_getbit(((end_t *)u)->a); }
static void put_bit(void *u, int bit) { v90m_async_putbit(((end_t *)u)->a, bit); }

static void on_event(void *u, v90m_event ev)
{
    end_t *e = u;
    v90m_state st;
    double t = *e->k / 8000.0;
    v90m_get_state(e->m, &st);
    switch (ev) {
    case V90M_EV_CONNECTED:
        printf("%7.3f s  %-8s CONNECT %d/%d %s%s\n", t, e->who, st.tx_bps, st.rx_bps, v90m_conn_name(v90m_get_conn(e->m)), st.used_v8 ? " (V.8)" : " (no V.8)");
        break;
    case V90M_EV_RATES:
        printf("%7.3f s  %-8s rates now %d/%d %s\n", t, e->who, st.tx_bps, st.rx_bps, v90m_conn_name(st.modulation));
        break;
    case V90M_EV_ENDED:
        printf("%7.3f s  %-8s ended: %s\n", t, e->who, (unsigned)st.end < sizeof end_name / sizeof end_name[0] ? end_name[st.end] : "other");
        break;
    default: break;
    }
}

static int end_open(end_t *e, const char *who, v90m_role role, unsigned mods, uint32_t opts, int cap, long *k)
{
    v90m_cfg c;
    int err;
    memset(e, 0, sizeof *e);
    e->who = who; e->k = k;
    if (!(e->a = v90m_async_create(&err))) return err;
    v90m_cfg_default(&c);
    c.role = role;
    c.modulations = mods;
    c.options = opts;
    c.max_down_bps = cap; c.max_up_bps = cap;
    c.getbit = get_bit; c.putbit = put_bit; c.on_event = on_event; c.user = e;
    if (!(e->m = v90m_create(&c, &err))) return err;
    return V90M_OK;
}

static void put16(FILE *f, unsigned v) { fputc(v & 255, f); fputc((v >> 8) & 255, f); }
static void put32(FILE *f, unsigned long v) { put16(f, v & 0xffff); put16(f, (v >> 16) & 0xffff); }
static void wav_header(FILE *f, int ch, unsigned long frames)
{
    unsigned long bytes = frames * ch * 2;
    fwrite("RIFF", 1, 4, f); put32(f, 36 + bytes); fwrite("WAVEfmt ", 1, 8, f);
    put32(f, 16); put16(f, 1); put16(f, ch); put32(f, 8000); put32(f, 8000UL * ch * 2); put16(f, ch * 2); put16(f, 16);
    fwrite("data", 1, 4, f); put32(f, bytes);
}

#define MAXS (8000L * 90)
static int16_t lcl[MAXS], lan[MAXS];

static int16_t sat(long v) { return v > 32767 ? 32767 : v < -32768 ? -32768 : (int16_t)v; }

int main(int argc, char **argv)
{
    const profile_t *p = NULL;
    static end_t cl, an;
    const char *to_an = "hello from the caller", *to_cl = "hello from the answerer";
    long k, k_sent = -1, k_done = -1, k_conn = -1, n;
    int16_t cl_rx = 0, an_rx = 0, peak = 1;
    int i, err, ok;
    char path[512];
    FILE *f;

    if (argc != 3) { fprintf(stderr, "usage: gen_handshake PROFILE OUTBASE\n"); return 2; }
    for (i = 0; i < (int)(sizeof profiles / sizeof profiles[0]); i++) if (!strcmp(argv[1], profiles[i].name)) p = &profiles[i];
    if (!p) { fprintf(stderr, "unknown profile\n"); return 2; }

    printf("libv90modem %s, profile %s: %s\n", v90m_version(), p->name, p->what);
    printf("caller modulations 0x%x options 0x%x; answerer modulations 0x%x options 0x%x; rate ceiling %d; legacy %d\n",
           p->cl_mods, (unsigned)p->cl_opts, p->an_mods, (unsigned)p->an_opts, p->cap, p->legacy);
    if ((err = end_open(&cl, "caller", V90M_ROLE_ORIGINATE, p->cl_mods, p->cl_opts, p->cap, &k)) != V90M_OK
        || (err = end_open(&an, "answerer", V90M_ROLE_ANSWER, p->an_mods, p->an_opts, p->cap, &k)) != V90M_OK) {
        fprintf(stderr, "could not make the modems: error %d\n", err);
        return 1;
    }
    if (p->legacy >= 0) {
        if (p->legacy != V90M_CONN_BELL212A && (err = v90m_set_legacy(cl.m, (v90m_conn)p->legacy)) != V90M_OK) printf("caller set_legacy: error %d\n", err);
        if ((err = v90m_set_legacy(an.m, (v90m_conn)p->legacy)) != V90M_OK) printf("answerer set_legacy: error %d\n", err);
    }
    if (p->v32_uncoded) { v90m_set_v32_uncoded(cl.m); v90m_set_v32_uncoded(an.m); }

    for (k = 0; k < MAXS; k++) {
        int16_t cl_tx, an_tx;
        v90m_state sc, sa;
        v90m_process_linear(cl.m, &cl_rx, &cl_tx, 1);
        v90m_process_linear(an.m, &an_rx, &an_tx, 1);
        lcl[k] = cl_tx; lan[k] = an_tx;
        an_rx = cl_tx; cl_rx = an_tx;
        v90m_get_state(cl.m, &sc);
        v90m_get_state(an.m, &sa);
        if (sc.end != V90M_END_NONE && k_done < 0) { k++; break; }
        if (k_conn < 0 && sc.connected && sa.connected) k_conn = k;
        if (k_sent < 0 && sc.moving && sa.moving) {
            v90m_async_write(cl.a, (const uint8_t *)to_an, strlen(to_an));
            v90m_async_write(an.a, (const uint8_t *)to_cl, strlen(to_cl));
            k_sent = k;
            printf("%7.3f s  data moving both ways\n", k / 8000.0);
        }
        cl.n += v90m_async_read(cl.a, (uint8_t *)cl.got + cl.n, sizeof cl.got - 1 - cl.n);
        an.n += v90m_async_read(an.a, (uint8_t *)an.got + an.n, sizeof an.got - 1 - an.n);
        if (k_done < 0 && cl.n == strlen(to_cl) && an.n == strlen(to_an)) {
            k_done = k;
            cl.got[cl.n] = an.got[an.n] = 0;
            printf("%7.3f s  caller got \"%s\"; answerer got \"%s\"\n", k / 8000.0, cl.got, an.got);
        }
        /* 1.5 s of data after the text has crossed, then hang up */
        if (k_done >= 0 && k == k_done + 12000) {
            if (v90m_cleardown(cl.m) != V90M_OK) { printf("%7.3f s  caller hangs up (no cleardown in %s)\n", k / 8000.0, v90m_conn_name(sc.modulation)); k++; break; }
            printf("%7.3f s  caller begins cleardown\n", k / 8000.0);
        }
        if (k_done >= 0 && k > k_done + 12000 && ((sc.end != V90M_END_NONE && sa.end != V90M_END_NONE) || k > k_done + 12000 + 16000)) { k++; break; }
    }
    n = k;
    ok = k_done >= 0;
    printf("%s; line time %.2f s\n", ok ? "data verified both ways" : "NO DATA: handshake did not complete", n / 8000.0);

    v90m_destroy(cl.m); v90m_async_destroy(cl.a); v90m_destroy(an.m); v90m_async_destroy(an.a);

    for (k = 0; k < n; k++) {
        int16_t a = lcl[k] < 0 ? -lcl[k] : lcl[k], b = lan[k] < 0 ? -lan[k] : lan[k];
        if (a > peak) peak = a;
        if (b > peak) peak = b;
    }
    printf("peak sample on the line %d (linear, V.90 Table 1 scale)\n", peak);

    /* fixed gain: the G.711 full scale (8159 on this scale) to near 16-bit
     * full scale; the mix at half of that so two full-scale ends never clip */
    snprintf(path, sizeof path, "%s.stereo.wav", argv[2]);
    if (!(f = fopen(path, "wb"))) return 1;
    wav_header(f, 2, n);
    for (k = 0; k < n; k++) { put16(f, (uint16_t)sat(lcl[k] * 4L)); put16(f, (uint16_t)sat(lan[k] * 4L)); }
    fclose(f);
    snprintf(path, sizeof path, "%s.wav", argv[2]);
    if (!(f = fopen(path, "wb"))) return 1;
    wav_header(f, 1, n);
    for (k = 0; k < n; k++) put16(f, (uint16_t)sat(((long)lcl[k] + lan[k]) * 2L));
    fclose(f);
    return ok ? 0 : 1;

}
