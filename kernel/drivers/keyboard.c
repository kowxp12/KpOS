#include "input_queue.h"
#include "keyboard.h"
#include "shell.h"

#define RELEASE_BIT 0x80
#define SC_LSHIFT   0x2A
#define SC_RSHIFT   0x36
#define SC_CTRL     0x1D
#define SC_ALT      0x38
#define SC_EXTENDED 0xE0

/* US layout. Index = scancode. Values are CP437 codes, which match ASCII here. */
static const unsigned char us_plain[128] = {
    [0x02] = '1', [0x03] = '2', [0x04] = '3', [0x05] = '4',
    [0x06] = '5', [0x07] = '6', [0x08] = '7', [0x09] = '8',
    [0x0A] = '9', [0x0B] = '0', [0x0C] = '-', [0x0D] = '=',
    [0x0E] = '\b', [0x1C] = '\n', [0x39] = ' ',

    [0x10] = 'q', [0x11] = 'w', [0x12] = 'e', [0x13] = 'r',
    [0x14] = 't', [0x15] = 'y', [0x16] = 'u', [0x17] = 'i',
    [0x18] = 'o', [0x19] = 'p', [0x1A] = '[', [0x1B] = ']',

    [0x1E] = 'a', [0x1F] = 's', [0x20] = 'd', [0x21] = 'f',
    [0x22] = 'g', [0x23] = 'h', [0x24] = 'j', [0x25] = 'k',
    [0x26] = 'l', [0x27] = ';', [0x28] = '\'', [0x29] = '`',
    [0x2B] = '\\',

    [0x2C] = 'z', [0x2D] = 'x', [0x2E] = 'c', [0x2F] = 'v',
    [0x30] = 'b', [0x31] = 'n', [0x32] = 'm', [0x33] = ',',
    [0x34] = '.', [0x35] = '/',
};

static const unsigned char us_shift[128] = {
    [0x02] = '!', [0x03] = '@', [0x04] = '#', [0x05] = '$',
    [0x06] = '%', [0x07] = '^', [0x08] = '&', [0x09] = '*',
    [0x0A] = '(', [0x0B] = ')', [0x0C] = '_', [0x0D] = '+',
    [0x0E] = '\b', [0x1C] = '\n', [0x39] = ' ',

    [0x10] = 'Q', [0x11] = 'W', [0x12] = 'E', [0x13] = 'R',
    [0x14] = 'T', [0x15] = 'Y', [0x16] = 'U', [0x17] = 'I',
    [0x18] = 'O', [0x19] = 'P', [0x1A] = '{', [0x1B] = '}',

    [0x1E] = 'A', [0x1F] = 'S', [0x20] = 'D', [0x21] = 'F',
    [0x22] = 'G', [0x23] = 'H', [0x24] = 'J', [0x25] = 'K',
    [0x26] = 'L', [0x27] = ':', [0x28] = '"', [0x29] = '~',
    [0x2B] = '|',

    [0x2C] = 'Z', [0x2D] = 'X', [0x2E] = 'C', [0x2F] = 'V',
    [0x30] = 'B', [0x31] = 'N', [0x32] = 'M', [0x33] = '<',
    [0x34] = '>', [0x35] = '?',
};

/* Keys that differ on the German (QWERTZ) layout: scancode, plain, shift.
   Umlauts and ß use their CP437 codes: ä 0x84, ö 0x94, ü 0x81,
   Ä 0x8E, Ö 0x99, Ü 0x9A, ß 0xE1, § 0x15, ° 0xF8. */
static const struct {
    unsigned char sc;
    unsigned char plain;
    unsigned char shift;
} de_keys[] = {
    { 0x15, 'z',  'Z'  },              /* Y and Z swap places */
    { 0x2C, 'y',  'Y'  },
    { 0x02, '1',  '!'  }, { 0x03, '2',  '"'  }, { 0x04, '3',  0x15 },
    { 0x05, '4',  '$'  }, { 0x06, '5',  '%'  }, { 0x07, '6',  '&'  },
    { 0x08, '7',  '/'  }, { 0x09, '8',  '('  }, { 0x0A, '9',  ')'  },
    { 0x0B, '0',  '='  },
    { 0x0C, 0xE1, '?'  },              /* ß */
    { 0x0D, '\'', '`'  },              /* approximation of ´ */
    { 0x1A, 0x81, 0x9A },              /* ü Ü */
    { 0x1B, '+',  '*'  },
    { 0x27, 0x94, 0x99 },              /* ö Ö */
    { 0x28, 0x84, 0x8E },              /* ä Ä */
    { 0x29, '^',  0xF8 },              /* ^ and ° */
    { 0x2B, '#',  '\'' },
    { 0x33, ',',  ';'  },
    { 0x34, '.',  ':'  },
    { 0x35, '-',  '_'  },
};

static unsigned char de_plain[128];
static unsigned char de_shift[128];

static const unsigned char *cur_plain = us_plain;
static const unsigned char *cur_shift = us_shift;
static const char *cur_name = "us";

static int extended = 0;     /* 1 after an 0xE0 prefix */
static int shift_held = 0;
static int ctrl_held = 0;
static int alt_held = 0;

static int same(const char *a, const char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

/* Build the German tables: start from US, then apply the differences */
static void build_de(void)
{
    for (unsigned int i = 0; i < 128; i++) {
        de_plain[i] = us_plain[i];
        de_shift[i] = us_shift[i];
    }
    for (unsigned int i = 0; i < sizeof(de_keys) / sizeof(de_keys[0]); i++) {
        de_plain[de_keys[i].sc] = de_keys[i].plain;
        de_shift[de_keys[i].sc] = de_keys[i].shift;
    }
}

int keyboard_set_layout(const char *name)
{
    if (same(name, "us")) {
        cur_plain = us_plain;
        cur_shift = us_shift;
        cur_name = "us";
        return 0;
    }
    if (same(name, "de")) {
        build_de();
        cur_plain = de_plain;
        cur_shift = de_shift;
        cur_name = "de";
        return 0;
    }
    return -1;
}

const char *keyboard_layout_name(void)
{
    return cur_name;
}

/* Every key goes to the event queue first, then to the shell as before */
static void key_out(int key)
{
    events_push(EV_KEY, (unsigned int)key, 0, 0);
    shell_input(key);
}

void keyboard_handle(unsigned char scancode)
{
    if (scancode == SC_EXTENDED) {
        extended = 1;
        return;
    }

    int is_ext = extended;
    extended = 0;

    int released = scancode & RELEASE_BIT;
    unsigned char code = scancode & 0x7F;

    /* Modifier keys: track press and release */
    if (code == SC_CTRL) {
        ctrl_held = !released;
        return;
    }
    if (code == SC_ALT) {
        alt_held = !released;
        return;
    }
    if (!is_ext && (code == SC_LSHIFT || code == SC_RSHIFT)) {
        shift_held = !released;
        return;
    }

    /* Ignore all other key releases */
    if (released)
        return;

    /* Extended keys: arrows, Home, End, Delete, keypad Enter */
    if (is_ext) {
        switch (code) {
        case 0x48: key_out(KEY_UP);    break;
        case 0x50: key_out(KEY_DOWN);  break;
        case 0x4B: key_out(KEY_LEFT);  break;
        case 0x4D: key_out(KEY_RIGHT); break;
        case 0x47: key_out(KEY_HOME);  break;
        case 0x4F: key_out(KEY_END);   break;
        case 0x1C: key_out('\n');      break;
        case 0x53:
            if (ctrl_held && alt_held)
                key_out(KEY_CAD);
            else
                key_out(KEY_DEL);
            break;
        default:
            break;
        }
        return;
    }

    if (code >= 128)
        return;

    unsigned char c = shift_held ? cur_shift[code] : cur_plain[code];
    if (!c)
        return;

    /* Ctrl + letter becomes a control code: Ctrl+C = 3, Ctrl+L = 12 */
    if (ctrl_held) {
        if (c >= 'A' && c <= 'Z')
            c += 32;
        if (c >= 'a' && c <= 'z')
            key_out(c & 0x1F);
        return;
    }

    key_out(c);
}