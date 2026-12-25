#!/usr/bin/env python3
"""Two virtual mice and two virtual keyboards through /dev/uinput (plain python3, needs root), each doing its own thing over
and over, so a test can check that every device is told apart:

    mouse 1   right 5 x 4 counts, left click, wheel up one notch
    mouse 2   down 5 x 4 counts, right click, wheel down one notch
    keyboard 1  types "abc"
    keyboard 2  types "XYZ" (holding its own left Shift)

    sudo python3 virtual_input.py [--seconds 60] [--delay 3] [--readable] [--replug 12]

--readable   makes the four /dev/input/event* files readable by everybody while they exist (then the game reads them with
             evdev; without it, a user outside the 'input' group sees them through XInput 2 only)
--replug S   unplugs mouse 2 after S seconds and plugs it in again 2 seconds later
"""
import argparse, fcntl, glob, os, struct, sys, time

UI_DEV_CREATE, UI_DEV_DESTROY, UI_DEV_SETUP = 0x5501, 0x5502, 0x405C5503
UI_SET_EVBIT, UI_SET_KEYBIT, UI_SET_RELBIT, UI_SET_PHYS = 0x40045564, 0x40045565, 0x40045566, 0x4008556C
EV_SYN, EV_KEY, EV_REL = 0, 1, 2
REL_X, REL_Y, REL_WHEEL = 0, 1, 8
BTN_LEFT, BTN_RIGHT, BTN_MIDDLE = 0x110, 0x111, 0x112
KEY = {'a': 30, 'b': 48, 'c': 46, 'x': 45, 'y': 21, 'z': 44, 'shift': 42}
BUS_VIRTUAL = 0x06


def log(*a):
    print('%.2f' % time.time(), *a, flush=True)


class Dev:
    def __init__(self, name, phys, product, mouse):
        self.name, self.phys, self.product, self.mouse = name, phys, product, mouse
        self.fd = None
        self.create()

    def create(self):
        fd = os.open('/dev/uinput', os.O_WRONLY | os.O_NONBLOCK)
        if self.mouse:
            fcntl.ioctl(fd, UI_SET_EVBIT, EV_KEY)
            fcntl.ioctl(fd, UI_SET_EVBIT, EV_REL)
            for b in (BTN_LEFT, BTN_RIGHT, BTN_MIDDLE):
                fcntl.ioctl(fd, UI_SET_KEYBIT, b)
            for r in (REL_X, REL_Y, REL_WHEEL):
                fcntl.ioctl(fd, UI_SET_RELBIT, r)
        else:
            fcntl.ioctl(fd, UI_SET_EVBIT, EV_KEY)
            for k in range(1, 128):  # a whole keyboard
                fcntl.ioctl(fd, UI_SET_KEYBIT, k)
        phys = (self.phys + '\0').encode()
        buf = bytearray(phys)
        fcntl.ioctl(fd, UI_SET_PHYS, bytes(buf))
        setup = struct.pack('HHHH80sI', BUS_VIRTUAL, 0x1209, self.product, 1, self.name.encode(), 0)
        fcntl.ioctl(fd, UI_DEV_SETUP, setup)
        fcntl.ioctl(fd, UI_DEV_CREATE)
        self.fd = fd
        log('created', self.name)

    def destroy(self):
        if self.fd is not None:
            fcntl.ioctl(self.fd, UI_DEV_DESTROY)
            os.close(self.fd)
            self.fd = None
            log('destroyed', self.name)

    def emit(self, t, c, v):
        os.write(self.fd, struct.pack('llHHi', 0, 0, t, c, v))

    def syn(self):
        self.emit(EV_SYN, 0, 0)

    def node(self):
        for n in glob.glob('/sys/class/input/event*/device/name'):
            if open(n).read().strip() == self.name:
                return '/dev/input/' + n.split('/')[4]
        return None


def tap(d, code, shift=False):
    if shift:
        d.emit(EV_KEY, KEY['shift'], 1); d.syn(); time.sleep(0.02)
    d.emit(EV_KEY, code, 1); d.syn(); time.sleep(0.03)
    d.emit(EV_KEY, code, 0); d.syn(); time.sleep(0.03)
    if shift:
        d.emit(EV_KEY, KEY['shift'], 0); d.syn(); time.sleep(0.02)


def click(d, b):
    d.emit(EV_KEY, b, 1); d.syn(); time.sleep(0.03)
    d.emit(EV_KEY, b, 0); d.syn(); time.sleep(0.03)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--seconds', type=float, default=60)
    ap.add_argument('--delay', type=float, default=3)
    ap.add_argument('--readable', action='store_true')
    ap.add_argument('--replug', type=float, default=0)
    a = ap.parse_args()
    devs = [Dev('GMManyMouse Virtual Mouse 1', 'gmmanymouse-virtual/mouse1', 1, True),
            Dev('GMManyMouse Virtual Mouse 2', 'gmmanymouse-virtual/mouse2', 2, True),
            Dev('GMManyMouse Virtual Keyboard 1', 'gmmanymouse-virtual/keyboard1', 3, False),
            Dev('GMManyMouse Virtual Keyboard 2', 'gmmanymouse-virtual/keyboard2', 4, False)]
    m1, m2, k1, k2 = devs
    time.sleep(1)

    def readable():
        if a.readable:
            for d in devs:
                n = d.node()
                if n:
                    os.chmod(n, 0o666)
                    log('readable', n, d.name)
    readable()
    t0 = time.time()
    time.sleep(a.delay)
    replugged = False
    cycle = 0
    try:
        while time.time() - t0 < a.seconds:
            if a.replug and not replugged and time.time() - t0 >= a.replug:
                m2.destroy(); time.sleep(2); m2.create(); time.sleep(1); readable()
                replugged = True
            cycle += 1
            for _ in range(5):
                m1.emit(EV_REL, REL_X, 4); m1.syn()
                m2.emit(EV_REL, REL_Y, 4); m2.syn()
                time.sleep(0.02)
            click(m1, BTN_LEFT)
            click(m2, BTN_RIGHT)
            m1.emit(EV_REL, REL_WHEEL, 1); m1.syn()
            m2.emit(EV_REL, REL_WHEEL, -1); m2.syn()
            for ch in 'abc':
                tap(k1, KEY[ch])
            for ch in 'xyz':
                tap(k2, KEY[ch], shift=True)
            log('cycle', cycle)
            time.sleep(1.0)
    finally:
        for d in devs:
            d.destroy()


if __name__ == '__main__':
    if os.geteuid() != 0:
        sys.exit('run it with sudo (it needs /dev/uinput)')
    main()
