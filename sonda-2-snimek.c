/* MIB2 cluster - PROBE 2: one screenshot of each display via QNX Screen (screen_read_display).
 * Reads only, changes nothing. Compile: QNX SDK 6.5 (Momentics 4.7, target armle-v7), same as opengl-render-qnx:
 *   qcc -Vgcc_ntoarmv7le -o sonda-2-snimek sonda-2-snimek.c -lscreen
 * If the compile fails on a missing constant/header, that is itself the result (SDK has no Screen API) - send the error output.
 * Run on the radio: /fs/sda0/sonda-2-snimek   -> /fs/sda0/snimek-<display>.ppm + console output
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <screen/screen.h>

typedef int (*read_display_fn)(screen_display_t, screen_buffer_t, int, const int *, int);

static int ulozit_ppm(const char *cesta, unsigned char *px, int w, int h, int stride) {
    FILE *f = fopen(cesta, "wb"); if (!f) { perror(cesta); return -1; }
    fprintf(f, "P6\n%d %d\n255\n", w, h);
    for (int y = 0; y < h; y++) {
        unsigned char *r = px + (size_t)y * stride;
        for (int x = 0; x < w; x++) { /* RGBA8888 in memory = B,G,R,A */
            unsigned char p[3] = { r[x*4+2], r[x*4+1], r[x*4+0] }; fwrite(p, 1, 3, f); }
    }
    fclose(f); return 0;
}

int main(void) {
    read_display_fn read_display = (read_display_fn)dlsym(RTLD_DEFAULT, "screen_read_display");
    printf("screen_read_display in library: %s\n", read_display ? "YES" : "NO");

    screen_context_t ctx = NULL;
    int typ = SCREEN_DISPLAY_MANAGER_CONTEXT;
    if (screen_create_context(&ctx, typ) != 0) {
        perror("screen_create_context(DISPLAY_MANAGER)");
        typ = SCREEN_APPLICATION_CONTEXT;
        if (screen_create_context(&ctx, typ) != 0) { perror("screen_create_context(APPLICATION)"); return 1; }
    }
    printf("context: %s\n", typ == SCREEN_DISPLAY_MANAGER_CONTEXT ? "display manager" : "application");

    int n = 0; screen_get_context_property_iv(ctx, SCREEN_PROPERTY_DISPLAY_COUNT, &n);
    printf("display count: %d\n", n);
    if (n <= 0) return 2;
    screen_display_t *disp = calloc(n, sizeof(*disp));
    screen_get_context_property_pv(ctx, SCREEN_PROPERTY_DISPLAYS, (void **)disp);

    for (int i = 0; i < n; i++) {
        int size[2] = {0, 0}, id = -1;
        screen_get_display_property_iv(disp[i], SCREEN_PROPERTY_SIZE, size);
        screen_get_display_property_iv(disp[i], SCREEN_PROPERTY_ID, &id);
        printf("display %d: id %d, %d x %d\n", i, id, size[0], size[1]);
        if (!read_display || size[0] <= 0) continue;

        screen_pixmap_t pix; screen_buffer_t buf; void *ptr = NULL; int stride = 0;
        int usage = SCREEN_USAGE_READ | SCREEN_USAGE_NATIVE, fmt = SCREEN_FORMAT_RGBA8888;
        if (screen_create_pixmap(&pix, ctx) != 0) { perror("screen_create_pixmap"); continue; }
        screen_set_pixmap_property_iv(pix, SCREEN_PROPERTY_USAGE, &usage);
        screen_set_pixmap_property_iv(pix, SCREEN_PROPERTY_FORMAT, &fmt);
        screen_set_pixmap_property_iv(pix, SCREEN_PROPERTY_BUFFER_SIZE, size);
        if (screen_create_pixmap_buffer(pix) != 0) { perror("screen_create_pixmap_buffer"); screen_destroy_pixmap(pix); continue; }
        screen_get_pixmap_property_pv(pix, SCREEN_PROPERTY_RENDER_BUFFERS, (void **)&buf);
        screen_get_buffer_property_pv(buf, SCREEN_PROPERTY_POINTER, &ptr);
        screen_get_buffer_property_iv(buf, SCREEN_PROPERTY_STRIDE, &stride);

        int rc = read_display(disp[i], buf, 0, NULL, 0);
        printf("  screen_read_display: %s\n", rc == 0 ? "OK" : "ERROR");
        if (rc == 0 && ptr) {
            char cesta[64]; snprintf(cesta, sizeof cesta, "/fs/sda0/snimek-%d.ppm", i);
            if (ulozit_ppm(cesta, ptr, size[0], size[1], stride) == 0) printf("  saved: %s\n", cesta);
        } else if (rc != 0) perror("  reason");
        screen_destroy_pixmap(pix);
    }
    free(disp); screen_destroy_context(ctx);
    return 0;
}
