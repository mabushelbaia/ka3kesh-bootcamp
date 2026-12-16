"""Draws the header pinout of each bootcamp board as SVGs, top and bottom view, on a black PCB.

Boards (key: source):
  waveshare-c6  Waveshare ESP32-C6-DEV-KIT-N8 / N16. Pins: Espressif's ESP32-C6-DevKitC-1 header
                tables (Waveshare's board is "compatible with the pinout of the ESP32-C6-DevKitC-1",
                and its wiki pinout image shows the same order). Outline and parts: Waveshare's
                dimension drawing (waveshare.com/wiki/ESP32-C6-DEV-KIT-N8) and schematic. To scale.
  devkitc1      Espressif ESP32-C6-DevKitC-1 v1.2. Pins: its user guide's J1/J3 tables. Outline and
                parts: Espressif's esp32-c6-devkitc-1-dimensions_v1.2.pdf. To scale.
  devkits3      Espressif ESP32-S3-DevKitC-1 v1.1, the board in the bootcamp kit. Pins: its user guide's
                J1/J3 tables. Outline and parts: Espressif's DXF_ESP32-S3-DevKitC-1_V1.1_20220429.pdf.
                To scale. Tagged with the robot's wiring from the Ka3kesh handbook.
  devkitv1      DOIT ESP32 DEVKIT V1, 30 pins (ESP32-WROOM-32). There is no official drawing, and the
                clones vary: pin order from mischianti.org's pinout; size from a measured board
                (28.2 x 51.8 mm); row spacing (25.4 mm), pin and part positions measured off a photo
                with the 2.54 mm pitch as the scale. Approximate, and labelled so.

Each board is drawn with one header pitch per row, so each pin's label sits on its pin.
Top view: antenna up, pin 1 at the antenna end. The bottom view flips the board left-to-right.

Run from the repo root:  python3 scripts/draw-pinout.py
Writes public/images/pinout/<key>-top.svg and <key>-bottom.svg for every board."""
import os
import sys
from html import escape

OUT_DIR = sys.argv[1] if len(sys.argv) > 1 else 'public/images/pinout'
ACCENT = '#06717d'

CAT = {  # category -> (fill, text colour)
    'gnd':   ('#1f2328', '#ffffff'),
    'pwr':   ('#c62828', '#ffffff'),
    'free':  (ACCENT, '#ffffff'),
    'board': ('#f08c00', '#ffffff'),
    'dbg':   ('#8d6e63', '#ffffff'),
    'nc':    ('#d0d5da', '#4b5158'),
}
TAG = {  # tag kind -> (fill, stroke, text)
    'use':  ('#fff1db', '#f08c00', '#8a4f00'),
    'adc':  ('#fde9a8', '#d9a400', '#6b5100'),
    'warn': ('#fde2e1', '#c62828', '#8e1b1b'),
    'bot':  ('#d9f7f6', ACCENT, '#0b3a44'),
}

def pin(name, cat, *tags):
    return (name, cat, list(tags))

def g(n, *tags):
    return pin(f'GPIO{n}', 'free', *tags)

def b(n, *tags):
    return pin(f'GPIO{n}', 'board', *tags)

GND = pin('GND', 'gnd')
NC = pin('NC', 'nc')
STRAP = ('warn', 'strapping')

# --- ESP32-C6 (both C6 boards share this pinout), pin 1 first, as in Espressif's tables
C6_J1 = [pin('3V3', 'pwr'), pin('RST', 'dbg', ('use', 'EN: low = reset')),
         g(4, ('adc', 'ADC1_CH4'), STRAP), g(5, ('adc', 'ADC1_CH5'), STRAP), g(6, ('adc', 'ADC1_CH6')),
         g(7), g(0, ('adc', 'ADC1_CH0')), g(1, ('adc', 'ADC1_CH1')), b(8, ('use', 'RGB LED'), STRAP),
         g(10), g(11), g(2, ('adc', 'ADC1_CH2')), g(3, ('adc', 'ADC1_CH3')), pin('5V', 'pwr'), GND, NC]
C6_J3 = [GND, b(16, ('use', 'U0TXD (Serial)')), b(17, ('use', 'U0RXD (Serial)')), g(15, STRAP),
         g(23), g(22), g(21), g(20), g(19), g(18), b(9, ('use', 'BOOT button'), STRAP), GND,
         b(13, ('use', 'USB D+')), b(12, ('use', 'USB D-')), GND, NC]
C6_NOTES = [
    'Every GPIO is 3.3 V only: never connect a 5 V signal (encoder, sensor, driver output) straight to a pin.',
    'Any free GPIO can be a PWM output (LEDC), I2C, SPI or UART pin: the GPIO matrix routes them.',
    'Strapping pins (GPIO4, 5, 8, 9, 15) are read at reset: keep parts that pull them high or low off them.',
]

# --- ESP32-S3 on the DevKitC-1, pin 1 first, as in Espressif's tables; 'bot' tags = the robot's wiring
def r(n, use, *tags):
    return g(n, ('bot', use), *tags)
S3_STRAP = ('warn', 'strapping')
PSRAM = ('warn', 'PSRAM on R8 boards')
S3_J1 = [pin('3V3', 'pwr', ('bot', 'MPU, encoders, EEP')), pin('3V3', 'pwr'), pin('RST', 'dbg', ('use', 'EN: low = reset')),
         r(4, 'DRV8833 AIN1'), r(5, 'DRV8833 AIN2'), r(6, 'DRV8833 BIN1'), r(7, 'DRV8833 BIN2'),
         r(15, 'left encoder A'), r(16, 'left encoder B'), r(17, 'right encoder A'), r(18, 'right encoder B'),
         r(8, 'MPU6050 SDA'), g(3, S3_STRAP), g(46, S3_STRAP), r(9, 'MPU6050 SCL'),
         g(10), g(11), g(12), g(13), g(14), pin('5V', 'pwr'), pin('GND', 'gnd', ('bot', 'common ground'))]
S3_J3 = [GND, b(43, ('use', 'TX (Serial)')), b(44, ('use', 'RX (Serial)')), g(1), g(2), g(42), g(41), g(40), g(39),
         b(38, ('use', 'RGB LED (v1.1)')), g(37, PSRAM), g(36, PSRAM), g(35, PSRAM),
         b(0, ('use', 'BOOT button'), S3_STRAP), g(45, S3_STRAP), b(48, ('use', 'RGB LED (v1.0)')), g(47), g(21),
         b(20, ('use', 'USB D+')), b(19, ('use', 'USB D-')), GND, GND]

# --- Classic ESP32 on the DOIT DevKit V1, top to bottom with the antenna up
INPUT_ONLY = ('warn', 'input only')
V1_LEFT = [pin('EN', 'dbg', ('use', 'low = reset')),
           g(36, ('adc', 'ADC1_CH0'), INPUT_ONLY), g(39, ('adc', 'ADC1_CH3'), INPUT_ONLY),
           g(34, ('adc', 'ADC1_CH6'), INPUT_ONLY), g(35, ('adc', 'ADC1_CH7'), INPUT_ONLY),
           g(32, ('adc', 'ADC1_CH4')), g(33, ('adc', 'ADC1_CH5')), g(25, ('adc', 'ADC2_CH8')),
           g(26, ('adc', 'ADC2_CH9')), g(27, ('adc', 'ADC2_CH7')), g(14, ('adc', 'ADC2_CH6')),
           g(12, ('adc', 'ADC2_CH5'), ('warn', 'strapping: keep low')), g(13, ('adc', 'ADC2_CH4')),
           GND, pin('VIN', 'pwr', ('use', '5 V in'))]
V1_RIGHT = [g(23), g(22), b(1, ('use', 'TX0 (Serial)')), b(3, ('use', 'RX0 (Serial)')), g(21), g(19),
            g(18), g(5, STRAP), g(17), g(16), g(4, ('adc', 'ADC2_CH0')),
            b(2, ('use', 'blue LED'), ('adc', 'ADC2_CH2'), STRAP), g(15, ('adc', 'ADC2_CH3'), STRAP),
            GND, pin('3V3', 'pwr')]

FONT = "ui-monospace, 'SFMono-Regular', Menlo, Consolas, 'Liberation Mono', monospace"
ROW = 40                 # one header pitch
MM = ROW / 2.54          # sketch pixels per mm
NAME_W = 76
CH = 7.3                 # approx char width at 11.5px mono
W = 1600
BY = 190                 # board's top edge; set per board in draw()

out = []
B = {}                   # the board being drawn

def add(s):
    out.append(s)

def tag_w(label):
    return round(len(label) * CH + 16)

def rect(x, y, w, h, fill, stroke=None, r=0, dash=None, sw=1.5):
    s = f' stroke="{stroke}" stroke-width="{sw}"' if stroke else ''
    if dash:
        s += f' stroke-dasharray="{dash}"'
    add(f'<rect x="{x:.1f}" y="{y:.1f}" width="{w:.1f}" height="{h:.1f}" rx="{r}" fill="{fill}"{s}/>')

def text(x, y, s, size=12, fill='#1f2328', anchor='middle', weight='600'):
    add(f'<text x="{x:.1f}" y="{y:.1f}" font-family="{FONT}" font-size="{size}" font-weight="{weight}" fill="{fill}" text-anchor="{anchor}" dominant-baseline="central">{escape(s)}</text>')

def bx():
    return (W - B['w'] * MM) / 2

def at(xmm, ymm, mirror):
    """Board mm (from the top-left corner, top view) to SVG pixels."""
    x = B['w'] - xmm if mirror else xmm
    return bx() + x * MM, BY + ymm * MM

# --- parts, shared by the boards
def module(y_top, overhang=0.0):
    """A WROOM module, 18 x 25.5 mm, antenna end up; `overhang` mm of it past the board's top edge."""
    x, y = at(B['w'] / 2, y_top - overhang, False)
    rect(x - 9 * MM, y, 18 * MM, 25.5 * MM, '#2b2f36', '#4b5158', r=3)
    rect(x - 8 * MM, y + 6.6 * MM, 16 * MM, 18.2 * MM, '#c3c9cf', '#8d969e', r=3)
    text(x, y + 3.3 * MM, 'antenna: keep clear', 11, '#c3c9cf')
    text(x, y + 15.5 * MM, B['chip'], 15, '#1f2328', weight='800')
    text(x, y + 15.5 * MM + 20, B['module'], 11.5, '#4b5158')

def antenna_below(overhang):
    """From below, only the part of the module past the board's top edge shows."""
    x, y = at(B['w'] / 2, -overhang, True)
    rect(x - 9 * MM, y, 18 * MM, overhang * MM, '#2b2f36', '#4b5158', r=3)

def usb(xa, xb, y0, y1, mirror, label):
    xl, y = at(xa, y0, mirror)
    xr, y2 = at(xb, y1, mirror)
    left = min(xl, xr)
    rect(left, y, abs(xr - xl), y2 - y, '#9aa4ae', '#6b7178', r=6)
    text(left + abs(xr - xl) / 2, y2 + 16, label, 12, '#1f2328', weight='800')

def button(xmm, ymm, label, side):
    """A tactile button; its label above it, or to one side (+1 right, -1 left)."""
    x, y = at(xmm, ymm, False)
    rect(x - 14, y - 14, 28, 28, '#d8dde2', r=3)
    add(f'<circle cx="{x:.1f}" cy="{y:.1f}" r="8" fill="#1f2328"/>')
    if side == 'above':
        text(x, y - 26, label, 10.5, '#ffffff', weight='700')
    else:
        text(x + 20 * side, y, label, 10.5, '#ffffff', anchor='start' if side > 0 else 'end', weight='700')

def rgb_led(xmm, ymm, label):
    x, y = at(xmm, ymm, False)
    rect(x - 9, y - 9, 18, 18, '#f4f4f4', '#8d969e', r=3)
    for dx, col in ((-4, '#d93025'), (0, '#2e9d4b'), (4, '#1a73e8')):
        add(f'<circle cx="{x + dx:.1f}" cy="{y:.1f}" r="2.4" fill="{col}"/>')
    text(x, y - 20, label, 10, '#ffffff', weight='700')

def led(xmm, ymm, colour, label):
    x, y = at(xmm, ymm, False)
    rect(x - 6, y - 4, 12, 8, colour, r=2)
    text(x, y - 16, label, 10, '#ffffff', weight='700')

def holes(inset, r_mm=1.1, mirror=False):
    for hx in (inset, B['w'] - inset):
        for hy in (inset, B['h'] - inset):
            x, y = at(hx, hy, mirror)
            add(f'<circle cx="{x:.1f}" cy="{y:.1f}" r="{r_mm * MM:.1f}" fill="#d9a400"/>')
            add(f'<circle cx="{x:.1f}" cy="{y:.1f}" r="{r_mm * 0.55 * MM:.1f}" fill="#ffffff"/>')

# --- each board's own parts
def parts_waveshare(mirror):
    holes(1.77, mirror=mirror)
    usb(B['w'] / 2 - 4.5, B['w'] / 2 + 4.5, B['h'] - 3.2, B['h'] + 1.1, mirror, 'USB-C')
    if mirror:
        return
    module(0.6)
    rgb_led(4.2, 52.1, 'RGB · GPIO8')
    led(20.0, 52.4, '#d93025', 'PWR')
    button(2.6, B['h'] - 7.4, 'RESET', +1)
    button(B['w'] - 2.6, B['h'] - 7.4, 'BOOT · GPIO9', -1)

def parts_devkitc1(mirror):
    usb(1.0, 10.1, 45.0, 52.4, mirror, 'UART (USB-C)')
    usb(15.4, 24.4, 45.0, 52.4, mirror, 'USB (USB-C)')
    if mirror:
        antenna_below(6.35)
        return
    module(0, overhang=6.35)
    rgb_led(6.5, 33.7, 'RGB · GPIO8')
    button(7.7, 39.1, 'RESET', 'above')
    button(17.8, 39.1, 'BOOT · GPIO9', 'above')

def parts_devkits3(mirror):
    usb(1.9, 10.1, 56.4, 63.6, mirror, 'UART port')
    usb(15.3, 23.5, 56.4, 63.6, mirror, 'USB port')
    if mirror:
        antenna_below(6.35)
        return
    module(0, overhang=6.35)
    rgb_led(7.3, 33.5, 'RGB · GPIO38 or 48')
    button(7.5, 48.8, 'BOOT · GPIO0', 'above')
    button(17.8, 48.8, 'RESET', 'above')

def parts_devkitv1(mirror):
    holes(2.4, r_mm=1.4, mirror=mirror)
    usb(B['w'] / 2 - 4.0, B['w'] / 2 + 4.0, B['h'] - 4.5, B['h'] + 0.8, mirror, 'micro-USB')
    if mirror:
        return
    module(0.5)
    led(B['w'] / 2 - 5.5, 31.0, '#d93025', 'PWR')
    led(B['w'] / 2 + 5.5, 31.0, '#1a73e8', 'GPIO2')
    button(5.6, 48.6, 'EN', 'above')
    button(B['w'] - 5.6, 48.6, 'BOOT · GPIO0', 'above')

BOARDS = {
    'devkits3': dict(
        title='ESP32-S3-DevKitC-1', maker='Espressif', chip='ESP32-S3', module='WROOM-1',
        w=25.40, h=62.74, pin_x=(1.27, 24.13), pin_y0=62.74 - 8.00 - 21 * 2.54, rows=22,
        left=S3_J1, right=S3_J3, names=('J1', 'J3'), parts=parts_devkits3, top_pad=6.35,
        notes=[
            'Every GPIO is 3.3 V only: never connect a 5 V signal (encoder, sensor, driver output) straight to a pin.',
            'Teal tags are the robot\'s wiring. The battery feeds only the DRV8833 (VM); the board runs from the UART port.',
            'Strapping pins (GPIO0, 3, 45, 46) are read at reset. GPIO19/20 are the USB port, GPIO43/44 the UART port.',
            'GPIO35, 36 and 37 belong to the PSRAM on N8R8 and N16R8 boards. The RGB LED is GPIO48 on v1.0, GPIO38 on v1.1.',
        ],
        source='Source: Espressif ESP32-S3-DevKitC-1 v1.1 user guide (header tables) and dimension drawing. To scale. Robot wiring: Ka3kesh handbook.'),
    'waveshare-c6': dict(
        title='ESP32-C6-DEV-KIT-N8 / N16', maker='Waveshare', chip='ESP32-C6', module='WROOM-1',
        w=25.36, h=55.00, pin_x=(1.25, 24.11), pin_y0=55.00 - 12.00 - 15 * 2.54, rows=16,
        left=C6_J1, right=C6_J3, names=('J1', 'J3'), parts=parts_waveshare, top_pad=0,
        notes=C6_NOTES + ['GPIO12/13 (native USB) and GPIO16/17 (CH343 serial) both reach the one USB-C port through a hub. Leave them free.'],
        source='Pins: Espressif ESP32-C6-DevKitC-1 header tables (same pinout). Board: Waveshare ESP32-C6-DEV-KIT-N8 wiki dimension drawing and schematic. To scale.'),
    'devkitc1': dict(
        title='ESP32-C6-DevKitC-1', maker='Espressif', chip='ESP32-C6', module='WROOM-1',
        w=25.40, h=51.80, pin_x=(1.27, 24.13), pin_y0=51.80 - 12.125 - 15 * 2.54, rows=16,
        left=C6_J1, right=C6_J3, names=('J1', 'J3'), parts=parts_devkitc1, top_pad=6.35,
        notes=C6_NOTES + ['GPIO12/13 are the native USB port (right USB-C); GPIO16/17 go to the UART port (left USB-C). Leave them free.'],
        source='Source: Espressif ESP32-C6-DevKitC-1 v1.2 user guide (header tables) and dimension drawing. To scale.'),
    'devkitv1': dict(
        title='ESP32 DevKit V1 (30-pin)', maker='DOIT and clones', chip='ESP32', module='WROOM-32',
        w=28.2, h=51.8, pin_x=(1.4, 26.8), pin_y0=6.1, rows=15,
        left=V1_LEFT, right=V1_RIGHT, names=('', ''), parts=parts_devkitv1, top_pad=0,
        notes=[
            'Every GPIO is 3.3 V only: never connect a 5 V signal (encoder, sensor, driver output) straight to a pin.',
            'GPIO34, 35, 36 (VP) and 39 (VN) are inputs only, with no pull-ups: fine for encoders with their own pull-ups.',
            'ADC2 pins stop working as analog inputs while Wi-Fi is on: read analog values on ADC1 pins.',
            'Strapping pins (GPIO0, 2, 5, 12, 15) are read at reset. GPIO12 high at boot stops the board: keep it low.',
        ],
        source='No official drawing: pin order from mischianti.org; size from a measured board. Layout approximate, clones vary.'),
}

VIEWS = {'top': 'top view (component side)', 'bottom': 'bottom view (solder side)'}

def board(view):
    mirror = view == 'bottom'
    x0 = bx()
    add(f'<rect x="{x0:.1f}" y="{BY:.1f}" width="{B["w"] * MM:.1f}" height="{B["h"] * MM:.1f}" rx="{1.0 * MM:.1f}" '
        f'fill="{"#16181b" if not mirror else "#24272c"}" stroke="#000000" stroke-width="2"'
        + (' stroke-dasharray="8 6"' if mirror else '') + '/>')
    B['parts'](mirror)
    if mirror:
        lines = ['Seen from below,', 'flipped', 'left-to-right.', '', 'Pin 1 is still at', 'the antenna end.']
        for i, s_ in enumerate(lines):
            text(x0 + B['w'] * MM / 2, BY + 16 * MM + i * 22, s_, 12.5, '#ffffff')
    for col in (0, 1):
        for i in range(B['rows']):
            x, y = at(B['pin_x'][col], B['pin_y0'] + i * 2.54, mirror)
            if i == 0:
                rect(x - 8, y - 8, 16, 16, '#d9a400')
            else:
                add(f'<circle cx="{x:.1f}" cy="{y:.1f}" r="8" fill="#d9a400"/>')
            text(x, y, str(i + 1), 8, '#2b2f36', weight='800')
        if B['names'][col]:
            x, y = at(B['pin_x'][col], B['pin_y0'], mirror)
            text(x, y - 34, B['names'][col], 17, '#1f2328', weight='800')

def labels(view):
    mirror = view == 'bottom'
    for col, pins in enumerate((B['left'], B['right'])):
        for i, p in enumerate(pins):
            x, y = at(B['pin_x'][col], B['pin_y0'] + i * 2.54, mirror)
            left = x < W / 2
            d = -1 if left else 1
            edge = bx() if left else bx() + B['w'] * MM
            nx = edge + d * (18 + NAME_W / 2)
            add(f'<line x1="{x + d * 9:.1f}" y1="{y:.1f}" x2="{nx - d * NAME_W / 2:.1f}" y2="{y:.1f}" stroke="#8d969e" stroke-width="1.5"/>')
            name, cat, tags = p
            fill, fg = CAT[cat]
            rect(nx - NAME_W / 2, y - 12, NAME_W, 24, fill, r=12)
            text(nx, y, name, 13, fg, weight='700')
            tx = nx + d * (NAME_W / 2 + 8)
            for kind, lbl in tags:
                w = tag_w(lbl)
                tf, ts, tfg = TAG[kind]
                lx = tx - w if d < 0 else tx
                rect(lx, y - 10, w, 20, tf, ts, r=4)
                text(lx + w / 2, y, lbl, 11.5, tfg)
                tx += d * (w + 6)

def draw(view):
    global BY
    out.clear()
    BY = 170 + B['top_pad'] * MM
    legend_y = BY + B['h'] * MM + 120
    H = int(legend_y + 140 + len(B['notes']) * 30 + 50)
    add(f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" width="{W}" height="{H}">')
    add(f'<rect width="{W}" height="{H}" fill="#ffffff"/>')
    text(60, 62, B['title'], 34, '#1f2328', anchor='start', weight='800')
    hdr = f"Headers {B['names'][0]} and {B['names'][1]}" if B['names'][0] else f"Both {B['rows']}-pin headers"
    text(60, 98, f"{B['maker']} · {hdr}, {VIEWS[view]}", 16, '#4b5158', anchor='start')
    text(W - 60, 62, 'KA3KESH', 22, ACCENT, anchor='end', weight='800')
    text(W - 60, 92, 'ka3kesh.birzeit.me/setup/pinout', 13, '#4b5158', anchor='end')
    board(view)
    labels(view)

    add(f'<rect x="0" y="{legend_y - 40:.1f}" width="{W}" height="{H - legend_y + 40:.1f}" fill="#f3f5f7"/>')
    items = [('gnd', 'Ground'), ('pwr', 'Power'), ('free', 'Free GPIO'),
             ('board', 'GPIO wired on the board'), ('dbg', 'Reset'), ('nc', 'Not connected')]
    for i, (cat, lbl) in enumerate(items):
        x, y = 60 + (i // 3) * 360, legend_y + (i % 3) * 38
        rect(x, y - 11, 46, 22, CAT[cat][0], r=11)
        text(x + 62, y, lbl, 15, '#1f2328', anchor='start')
    tagitems = [('use', 'BOOT button', 'What the board wires to it'), ('adc', 'ADC1_CH0', 'Analog input'),
                ('warn', 'strapping', 'Take care: read at reset, or input only')]
    if any(k == 'bot' for p in B['left'] + B['right'] for k, _ in p[2]):
        tagitems[1] = ('bot', 'DRV8833 AIN1', 'Robot wiring (handbook)')
    for i, (kind, sample, lbl) in enumerate(tagitems):
        x, y = 820, legend_y + i * 38
        fill, stroke, fg = TAG[kind]
        w = tag_w(sample)
        rect(x, y - 10, w, 20, fill, stroke, r=4)
        text(x + w / 2, y, sample, 11.5, fg)
        text(x + w + 14, y, lbl, 15, '#1f2328', anchor='start')
    for i, s in enumerate(B['notes']):
        text(60, legend_y + 130 + i * 30, s, 14, '#1f2328', anchor='start')
    text(60, H - 30, B['source'], 12, '#6b7178', anchor='start', weight='500')
    add('</svg>')
    return '\n'.join(out)

os.makedirs(OUT_DIR, exist_ok=True)
for key, board_def in BOARDS.items():
    B.clear()
    B.update(board_def)
    for view in VIEWS:
        path = f'{OUT_DIR}/{key}-{view}.svg'
        open(path, 'w').write(draw(view))
        print('wrote', path)
