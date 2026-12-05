#!/bin/ksh
# MIB2 cluster - PROBE 1 (read-only, changes nothing, installs nothing)
# Run on the radio:  ksh /fs/sda0/sonda-1-shell.sh
# Result: /fs/sda0/sonda-1.txt (on the SD card) - please send it back.
O=/fs/sda0/sonda-1.txt
[ -d /fs/sda0 ] || O=/tmp/sonda-1.txt
{
echo "=== PROBE 1 $(date)"
echo "--- system"; uname -a; cat /etc/version* 2>/dev/null | head -20
echo "--- graphics libraries"
for d in /lib /usr/lib /mnt/app/lib /mnt/app/usr/lib /eso/lib /eso/hmi/lib /usr/lib/graphics; do
  [ -d $d ] && ls -l $d 2>/dev/null | grep -i -E "screen|gf|egl|gles|wfd|kd|openvg|img|gpu|display|layer" | sed "s|^|$d: |"
done
echo "--- do the libraries expose screen-capture functions? (match count)"
for f in $(ls /lib/libscreen* /usr/lib/libscreen* /usr/lib/graphics/*/libscreen* 2>/dev/null); do
  for s in screen_read_display screen_read_window screen_create_context screen_get_context_property_pv; do
    n=$(grep -c "$s" "$f" 2>/dev/null); echo "$f  $s: ${n:-0}"; done; done
for f in $(ls /lib/libgf* /usr/lib/libgf* 2>/dev/null); do
  for s in gf_layer_attach gf_surface_attach_by_sid gf_draw_blit2 gf_display_query; do
    n=$(grep -c "$s" "$f" 2>/dev/null); echo "$f  $s: ${n:-0}"; done; done
echo "--- running graphics processes"
pidin -f an 2>/dev/null | grep -i -E "screen|io-display|gf|dmdt|layer|display|graphics|hmi|carplay|aap|androidauto|most|video" | head -60
echo "--- devices"; ls -l /dev 2>/dev/null | grep -i -E "screen|display|gf|fb|layer|gpu|most|video" | head -40
echo "--- tools"; for t in dmdt screenshot screencap gf_screenshot; do w=$(which $t 2>/dev/null); [ -n "$w" ] && echo "$t: $w"; done
ls /eso/bin/apps 2>/dev/null | head -60
echo "--- graphics config (file names)"
ls -R /etc/system/config 2>/dev/null | grep -i -E "graphics|display|screen|gf" | head -20
ls /usr/lib/graphics 2>/dev/null
echo "=== END"
} > $O 2>&1
echo "Done: $O"
