#include <ansidecl.h>
#include <localeinfo.h>
#include <stddef.h>
#include <ctype.h>

CONST unsigned short int __ctype_b_KOI_8 [] =
  {
    0,
    _IScntrl,							/* 0 (^@)*/
    _IScntrl,							/* 1 ()*/
    _IScntrl,							/* 2 ()*/
    _IScntrl,							/* 3 ()*/
    _IScntrl,							/* 4 ()*/
    _IScntrl,							/* 5 ()*/
    _IScntrl,							/* 6 ()*/
    _IScntrl,							/* 7 ()*/
    _IScntrl,							/* 8 ()*/
    _IScntrl|_ISspace|_ISblank,					/* 9 (	)*/
    _IScntrl|_ISspace,						/* 10 ()*/
    _IScntrl|_ISspace,						/* 11 ()*/
    _IScntrl|_ISspace,						/* 12 ()*/
    _IScntrl|_ISspace,						/* 13 ()*/
    _IScntrl,							/* 14 ()*/
    _IScntrl,							/* 15 ()*/
    _IScntrl,							/* 16 ()*/
    _IScntrl,							/* 17 ()*/
    _IScntrl,							/* 18 ()*/
    _IScntrl,							/* 19 ()*/
    _IScntrl,							/* 20 ()*/
    _IScntrl,							/* 21 ()*/
    _IScntrl,							/* 22 ()*/
    _IScntrl,							/* 23 ()*/
    _IScntrl,							/* 24 ()*/
    _IScntrl,							/* 25 ()*/
    _IScntrl,							/* 26 ()*/
    _IScntrl,							/* 27 ()*/
    _IScntrl,							/* 28 ()*/
    _IScntrl,							/* 29 ()*/
    _IScntrl,							/* 30 ()*/
    _IScntrl,							/* 31 ()*/
    _ISspace|_NOgraph|_ISblank|_ISprint,			/* 32 ( )*/
    _ISpunct|_ISgraph|_ISprint,					/* 33 (!)*/
    _ISpunct|_ISgraph|_ISprint,					/* 34 (")*/
    _ISpunct|_ISgraph|_ISprint,					/* 35 (#)*/
    _ISpunct|_ISgraph|_ISprint,					/* 36 ($)*/
    _ISpunct|_ISgraph|_ISprint,					/* 37 (%)*/
    _ISpunct|_ISgraph|_ISprint,					/* 38 (&)*/
    _ISpunct|_ISgraph|_ISprint,					/* 39 (')*/
    _ISpunct|_ISgraph|_ISprint,					/* 40 (()*/
    _ISpunct|_ISgraph|_ISprint,					/* 41 ())*/
    _ISpunct|_ISgraph|_ISprint,					/* 42 (*)*/
    _ISpunct|_ISgraph|_ISprint,					/* 43 (+)*/
    _ISpunct|_ISgraph|_ISprint,					/* 44 (,)*/
    _ISpunct|_ISgraph|_ISprint,					/* 45 (-)*/
    _ISpunct|_ISgraph|_ISprint,					/* 46 (.)*/
    _ISpunct|_ISgraph|_ISprint,					/* 47 (/)*/
    _ISdigit|_IShex|_ISxdigit|_ISgraph|_ISprint,		/* 48 (0)*/
    _ISdigit|_IShex|_ISxdigit|_ISgraph|_ISprint,		/* 49 (1)*/
    _ISdigit|_IShex|_ISxdigit|_ISgraph|_ISprint,		/* 50 (2)*/
    _ISdigit|_IShex|_ISxdigit|_ISgraph|_ISprint,		/* 51 (3)*/
    _ISdigit|_IShex|_ISxdigit|_ISgraph|_ISprint,		/* 52 (4)*/
    _ISdigit|_IShex|_ISxdigit|_ISgraph|_ISprint,		/* 53 (5)*/
    _ISdigit|_IShex|_ISxdigit|_ISgraph|_ISprint,		/* 54 (6)*/
    _ISdigit|_IShex|_ISxdigit|_ISgraph|_ISprint,		/* 55 (7)*/
    _ISdigit|_IShex|_ISxdigit|_ISgraph|_ISprint,		/* 56 (8)*/
    _ISdigit|_IShex|_ISxdigit|_ISgraph|_ISprint,		/* 57 (9)*/
    _ISpunct|_ISgraph|_ISprint,					/* 58 (:)*/
    _ISpunct|_ISgraph|_ISprint,					/* 59 (;)*/
    _ISpunct|_ISgraph|_ISprint,					/* 60 (<)*/
    _ISpunct|_ISgraph|_ISprint,					/* 61 (=)*/
    _ISpunct|_ISgraph|_ISprint,					/* 62 (>)*/
    _ISpunct|_ISgraph|_ISprint,					/* 63 (?)*/
    _ISpunct|_ISgraph|_ISprint,					/* 64 (@)*/
    _ISupper|_IShex|_ISalpha|_ISxdigit|_ISgraph|_ISprint,	/* 65 (A)*/
    _ISupper|_IShex|_ISalpha|_ISxdigit|_ISgraph|_ISprint,	/* 66 (B)*/
    _ISupper|_IShex|_ISalpha|_ISxdigit|_ISgraph|_ISprint,	/* 67 (C)*/
    _ISupper|_IShex|_ISalpha|_ISxdigit|_ISgraph|_ISprint,	/* 68 (D)*/
    _ISupper|_IShex|_ISalpha|_ISxdigit|_ISgraph|_ISprint,	/* 69 (E)*/
    _ISupper|_IShex|_ISalpha|_ISxdigit|_ISgraph|_ISprint,	/* 70 (F)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 71 (G)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 72 (H)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 73 (I)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 74 (J)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 75 (K)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 76 (L)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 77 (M)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 78 (N)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 79 (O)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 80 (P)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 81 (Q)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 82 (R)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 83 (S)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 84 (T)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 85 (U)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 86 (V)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 87 (W)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 88 (X)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 89 (Y)*/
    _ISupper|_ISalpha|_ISgraph|_ISprint,			/* 90 (Z)*/
    _ISpunct|_ISgraph|_ISprint,					/* 91 ([)*/
    _ISpunct|_ISgraph|_ISprint,					/* 92 (\)*/
    _ISpunct|_ISgraph|_ISprint,					/* 93 (])*/
    _ISpunct|_ISgraph|_ISprint,					/* 94 (^)*/
    _ISpunct|_ISgraph|_ISprint,					/* 95 (_)*/
    _ISpunct|_ISgraph|_ISprint,					/* 96 (`)*/
    _ISlower|_IShex|_ISalpha|_ISxdigit|_ISgraph|_ISprint,	/* 97 (a)*/
    _ISlower|_IShex|_ISalpha|_ISxdigit|_ISgraph|_ISprint,	/* 98 (b)*/
    _ISlower|_IShex|_ISalpha|_ISxdigit|_ISgraph|_ISprint,	/* 99 (c)*/
    _ISlower|_IShex|_ISalpha|_ISxdigit|_ISgraph|_ISprint,	/* 100 (d)*/
    _ISlower|_IShex|_ISalpha|_ISxdigit|_ISgraph|_ISprint,	/* 101 (e)*/
    _ISlower|_IShex|_ISalpha|_ISxdigit|_ISgraph|_ISprint,	/* 102 (f)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 103 (g)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 104 (h)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 105 (i)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 106 (j)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 107 (k)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 108 (l)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 109 (m)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 110 (n)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 111 (o)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 112 (p)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 113 (q)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 114 (r)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 115 (s)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 116 (t)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 117 (u)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 118 (v)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 119 (w)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 120 (x)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 121 (y)*/
    _ISlower|_ISalpha|_ISgraph|_ISprint,			/* 122 (z)*/
    _ISpunct|_ISgraph|_ISprint,					/* 123 ({)*/
    _ISpunct|_ISgraph|_ISprint,					/* 124 (|)*/
    _ISpunct|_ISgraph|_ISprint,					/* 125 (})*/
    _ISpunct|_ISgraph|_ISprint,					/* 126 (~)*/
    _IScntrl,							/* 127 ()*/
    _IScntrl,							/* 128 (Ä)*/
    _IScntrl,							/* 129 (Å)*/
    _IScntrl,							/* 130 (Ç)*/
    _IScntrl,							/* 131 (É)*/
    _IScntrl,							/* 132 (Ñ)*/
    _IScntrl,							/* 133 (Ö)*/
    _IScntrl,							/* 134 (Ü)*/
    _IScntrl,							/* 135 (á)*/
    _IScntrl,							/* 136 (à)*/
    _IScntrl,							/* 137 (â)*/
    _IScntrl,							/* 138 (ä)*/
    _IScntrl,							/* 139 (ã)*/
    _IScntrl,							/* 140 (å)*/
    _IScntrl,							/* 141 (ç)*/
    _IScntrl,							/* 142 (é)*/
    _IScntrl,							/* 143 (è)*/
    _IScntrl,							/* 144 (ê)*/
    _IScntrl,							/* 145 (ë)*/
    _IScntrl,							/* 146 (í)*/
    _IScntrl,							/* 147 (ì)*/
    _IScntrl,							/* 148 (î)*/
    _IScntrl,							/* 149 (ï)*/
    _IScntrl,							/* 150 (ñ)*/
    _IScntrl,							/* 151 (ó)*/
    _IScntrl,							/* 152 (ò)*/
    _IScntrl,							/* 153 (ô)*/
    _IScntrl,							/* 154 (ö)*/
    _IScntrl,							/* 155 (õ)*/
    _IScntrl,							/* 156 (ú)*/
    _IScntrl,							/* 157 (ù)*/
    _IScntrl,							/* 158 (û)*/
    _IScntrl,							/* 159 (ü)*/
    _IScntrl,							/* 160 (†)*/
    _IScntrl,							/* 161 (°)*/
    _IScntrl,							/* 162 (¢)*/
    _ISlower|_ISgraph|_ISprint,					/* 163 (£)*/
    _IScntrl,							/* 164 (§)*/
    _IScntrl,							/* 165 (•)*/
    _IScntrl,							/* 166 (¶)*/
    _IScntrl,							/* 167 (ß)*/
    _IScntrl,							/* 168 (®)*/
    _IScntrl,							/* 169 (©)*/
    _IScntrl,							/* 170 (™)*/
    _IScntrl,							/* 171 (´)*/
    _IScntrl,							/* 172 (¨)*/
    _IScntrl,							/* 173 (≠)*/
    _IScntrl,							/* 174 (Æ)*/
    _IScntrl,							/* 175 (Ø)*/
    _IScntrl,							/* 176 (∞)*/
    _IScntrl,							/* 177 (±)*/
    _IScntrl,							/* 178 (≤)*/
    _IScntrl,							/* 179 (≥)*/
    _IScntrl,							/* 180 (¥)*/
    _IScntrl,							/* 181 (µ)*/
    _IScntrl,							/* 182 (∂)*/
    _IScntrl,							/* 183 (∑)*/
    _IScntrl,							/* 184 (∏)*/
    _IScntrl,							/* 185 (π)*/
    _IScntrl,							/* 186 (∫)*/
    _IScntrl,							/* 187 (ª)*/
    _IScntrl,							/* 188 (º)*/
    _IScntrl,							/* 189 (Ω)*/
    _IScntrl,							/* 190 (æ)*/
    _IScntrl,							/* 191 (ø)*/
    _ISlower|_ISgraph|_ISprint,					/* 192 (¿)*/
    _ISlower|_ISgraph|_ISprint,					/* 193 (¡)*/
    _ISlower|_ISgraph|_ISprint,					/* 194 (¬)*/
    _ISlower|_ISgraph|_ISprint,					/* 195 (√)*/
    _ISlower|_ISgraph|_ISprint,					/* 196 (ƒ)*/
    _ISlower|_ISgraph|_ISprint,					/* 197 (≈)*/
    _ISlower|_ISgraph|_ISprint,					/* 198 (∆)*/
    _ISlower|_ISgraph|_ISprint,					/* 199 («)*/
    _ISlower|_ISgraph|_ISprint,					/* 200 (»)*/
    _ISlower|_ISgraph|_ISprint,					/* 201 (…)*/
    _ISlower|_ISgraph|_ISprint,					/* 202 ( )*/
    _ISlower|_ISgraph|_ISprint,					/* 203 (À)*/
    _ISlower|_ISgraph|_ISprint,					/* 204 (Ã)*/
    _ISlower|_ISgraph|_ISprint,					/* 205 (Õ)*/
    _ISlower|_ISgraph|_ISprint,					/* 206 (Œ)*/
    _ISlower|_ISgraph|_ISprint,					/* 207 (œ)*/
    _ISlower|_ISgraph|_ISprint,					/* 208 (–)*/
    _ISlower|_ISgraph|_ISprint,					/* 209 (—)*/
    _ISlower|_ISgraph|_ISprint,					/* 210 (“)*/
    _ISlower|_ISgraph|_ISprint,					/* 211 (”)*/
    _ISlower|_ISgraph|_ISprint,					/* 212 (‘)*/
    _ISlower|_ISgraph|_ISprint,					/* 213 (’)*/
    _ISlower|_ISgraph|_ISprint,					/* 214 (÷)*/
    _ISlower|_ISgraph|_ISprint,					/* 215 (◊)*/
    _ISlower|_ISgraph|_ISprint,					/* 216 (ÿ)*/
    _ISlower|_ISgraph|_ISprint,					/* 217 (Ÿ)*/
    _ISlower|_ISgraph|_ISprint,					/* 218 (⁄)*/
    _ISlower|_ISgraph|_ISprint,					/* 219 (€)*/
    _ISlower|_ISgraph|_ISprint,					/* 220 (‹)*/
    _ISlower|_ISgraph|_ISprint,					/* 221 (›)*/
    _ISlower|_ISgraph|_ISprint,					/* 222 (ﬁ)*/
    _ISlower|_ISgraph|_ISprint,					/* 223 (ﬂ)*/
    _ISupper|_ISgraph|_ISprint,					/* 224 (‡)*/
    _ISupper|_ISgraph|_ISprint,					/* 225 (·)*/
    _ISupper|_ISgraph|_ISprint,					/* 226 (‚)*/
    _ISupper|_ISgraph|_ISprint,					/* 227 („)*/
    _ISupper|_ISgraph|_ISprint,					/* 228 (‰)*/
    _ISupper|_ISgraph|_ISprint,					/* 229 (Â)*/
    _ISupper|_ISgraph|_ISprint,					/* 230 (Ê)*/
    _ISupper|_ISgraph|_ISprint,					/* 231 (Á)*/
    _ISupper|_ISgraph|_ISprint,					/* 232 (Ë)*/
    _ISupper|_ISgraph|_ISprint,					/* 233 (È)*/
    _ISupper|_ISgraph|_ISprint,					/* 234 (Í)*/
    _ISupper|_ISgraph|_ISprint,					/* 235 (Î)*/
    _ISupper|_ISgraph|_ISprint,					/* 236 (Ï)*/
    _ISupper|_ISgraph|_ISprint,					/* 237 (Ì)*/
    _ISupper|_ISgraph|_ISprint,					/* 238 (Ó)*/
    _ISupper|_ISgraph|_ISprint,					/* 239 (Ô)*/
    _ISupper|_ISgraph|_ISprint,					/* 240 ()*/
    _ISupper|_ISgraph|_ISprint,					/* 241 (Ò)*/
    _ISupper|_ISgraph|_ISprint,					/* 242 (Ú)*/
    _ISupper|_ISgraph|_ISprint,					/* 243 (Û)*/
    _ISupper|_ISgraph|_ISprint,					/* 244 (Ù)*/
    _ISupper|_ISgraph|_ISprint,					/* 245 (ı)*/
    _ISupper|_ISgraph|_ISprint,					/* 246 (ˆ)*/
    _ISupper|_ISgraph|_ISprint,					/* 247 (˜)*/
    _ISupper|_ISgraph|_ISprint,					/* 248 (¯)*/
    _ISupper|_ISgraph|_ISprint,					/* 249 (˘)*/
    _ISupper|_ISgraph|_ISprint,					/* 250 (˙)*/
    _ISupper|_ISgraph|_ISprint,					/* 251 (˚)*/
    _ISupper|_ISgraph|_ISprint,					/* 252 (¸)*/
    _ISupper|_ISgraph|_ISprint,					/* 253 (˝)*/
    _ISupper|_ISgraph|_ISprint,					/* 254 (˛)*/
    _ISupper|_ISgraph|_ISprint,					/* 255 (ˇ)*/
  };

CONST unsigned char __ctype_tolower_KOI_8 [] =
  {
    '\377',
    '\000',
    '\001',
    '\002',
    '\003',
    '\004',
    '\005',
    '\006',
    '\007',
    '\010',
    '\011',
    '\012',
    '\013',
    '\014',
    '\015',
    '\016',
    '\017',
    '\020',
    '\021',
    '\022',
    '\023',
    '\024',
    '\025',
    '\026',
    '\027',
    '\030',
    '\031',
    '\032',
    '\033',
    '\034',
    '\035',
    '\036',
    '\037',
    '\040',
    '!',
    '"',
    '#',
    '$',
    '%',
    '&',
    '\'',
    '(',
    ')',
    '*',
    '+',
    ',',
    '-',
    '.',
    '/',
    '0',
    '1',
    '2',
    '3',
    '4',
    '5',
    '6',
    '7',
    '8',
    '9',
    ':',
    ';',
    '<',
    '=',
    '>',
    '?',
    '@',
    'a',
    'b',
    'c',
    'd',
    'e',
    'f',
    'g',
    'h',
    'i',
    'j',
    'k',
    'l',
    'm',
    'n',
    'o',
    'p',
    'q',
    'r',
    's',
    't',
    'u',
    'v',
    'w',
    'x',
    'y',
    'z',
    '[',
    '\\',
    ']',
    '^',
    '_',
    '`',
    'a',
    'b',
    'c',
    'd',
    'e',
    'f',
    'g',
    'h',
    'i',
    'j',
    'k',
    'l',
    'm',
    'n',
    'o',
    'p',
    'q',
    'r',
    's',
    't',
    'u',
    'v',
    'w',
    'x',
    'y',
    'z',
    '{',
    '|',
    '}',
    '~',
    '\177',
    'Ä',					/* 128 (Ä)*/
    'Å',					/* 129 (Å)*/
    'Ç',					/* 130 (Ç)*/
    'É',					/* 131 (É)*/
    'Ñ',					/* 132 (Ñ)*/
    'Ö',					/* 133 (Ö)*/
    'Ü',					/* 134 (Ü)*/
    'á',					/* 135 (á)*/
    'à',					/* 136 (à)*/
    'â',					/* 137 (â)*/
    'ä',					/* 138 (ä)*/
    'ã',					/* 139 (ã)*/
    'å',					/* 140 (å)*/
    'ç',					/* 141 (ç)*/
    'é',					/* 142 (é)*/
    'è',					/* 143 (è)*/
    'ê',					/* 144 (ê)*/
    'ë',					/* 145 (ë)*/
    'í',					/* 146 (í)*/
    'ì',					/* 147 (ì)*/
    'î',					/* 148 (î)*/
    'ï',					/* 149 (ï)*/
    'ñ',					/* 150 (ñ)*/
    'ó',					/* 151 (ó)*/
    'ò',					/* 152 (ò)*/
    'ô',					/* 153 (ô)*/
    'ö',					/* 154 (ö)*/
    'õ',					/* 155 (õ)*/
    'ú',					/* 156 (ú)*/
    'ù',					/* 157 (ù)*/
    'û',					/* 158 (û)*/
    'ü',					/* 159 (ü)*/
    '†',					/* 160 (†)*/
    '°',					/* 161 (°)*/
    '¢',					/* 162 (¢)*/
    '£',					/* 163 (£)*/
    '§',					/* 164 (§)*/
    '•',					/* 165 (•)*/
    '¶',					/* 166 (¶)*/
    'ß',					/* 167 (ß)*/
    '®',					/* 168 (®)*/
    '©',					/* 169 (©)*/
    '™',					/* 170 (™)*/
    '´',					/* 171 (´)*/
    '¨',					/* 172 (¨)*/
    '≠',					/* 173 (≠)*/
    'Æ',					/* 174 (Æ)*/
    'Ø',					/* 175 (Ø)*/
    '∞',					/* 176 (∞)*/
    '±',					/* 177 (±)*/
    '≤',					/* 178 (≤)*/
    '≥',					/* 179 (≥)*/
    '¥',					/* 180 (¥)*/
    'µ',					/* 181 (µ)*/
    '∂',					/* 182 (∂)*/
    '∑',					/* 183 (∑)*/
    '∏',					/* 184 (∏)*/
    'π',					/* 185 (π)*/
    '∫',					/* 186 (∫)*/
    'ª',					/* 187 (ª)*/
    'º',					/* 188 (º)*/
    'Ω',					/* 189 (Ω)*/
    'æ',					/* 190 (æ)*/
    'ø',					/* 191 (ø)*/
    '¿',					/* 192 (¿)*/
    '¡',					/* 193 (¡)*/
    '¬',					/* 194 (¬)*/
    '√',					/* 195 (√)*/
    'ƒ',					/* 196 (ƒ)*/
    '≈',					/* 197 (≈)*/
    '∆',					/* 198 (∆)*/
    '«',					/* 199 («)*/
    '»',					/* 200 (»)*/
    '…',					/* 201 (…)*/
    ' ',					/* 202 ( )*/
    'À',					/* 203 (À)*/
    'Ã',					/* 204 (Ã)*/
    'Õ',					/* 205 (Õ)*/
    'Œ',					/* 206 (Œ)*/
    'œ',					/* 207 (œ)*/
    '–',					/* 208 (–)*/
    '—',					/* 209 (—)*/
    '“',					/* 210 (“)*/
    '”',					/* 211 (”)*/
    '‘',					/* 212 (‘)*/
    '’',					/* 213 (’)*/
    '÷',					/* 214 (÷)*/
    '◊',					/* 215 (◊)*/
    'ÿ',					/* 216 (ÿ)*/
    'Ÿ',					/* 217 (Ÿ)*/
    '⁄',					/* 218 (⁄)*/
    '€',					/* 219 (€)*/
    '‹',					/* 220 (‹)*/
    '›',					/* 221 (›)*/
    'ﬁ',					/* 222 (ﬁ)*/
    'ﬂ',					/* 223 (ﬂ)*/
    '¿',					/* 224 (‡)*/
    '¡',					/* 225 (·)*/
    '¬',					/* 226 (‚)*/
    '√',					/* 227 („)*/
    'ƒ',					/* 228 (‰)*/
    '≈',					/* 229 (Â)*/
    '∆',					/* 230 (Ê)*/
    '«',					/* 231 (Á)*/
    '»',					/* 232 (Ë)*/
    '…',					/* 233 (È)*/
    ' ',					/* 234 (Í)*/
    'À',					/* 235 (Î)*/
    'Ã',					/* 236 (Ï)*/
    'Õ',					/* 237 (Ì)*/
    'Œ',					/* 238 (Ó)*/
    'œ',					/* 239 (Ô)*/
    '–',					/* 240 ()*/
    '—',					/* 241 (Ò)*/
    '“',					/* 242 (Ú)*/
    '”',					/* 243 (Û)*/
    '‘',					/* 244 (Ù)*/
    '’',					/* 245 (ı)*/
    '÷',					/* 246 (ˆ)*/
    '◊',					/* 247 (˜)*/
    'ÿ',					/* 248 (¯)*/
    'Ÿ',					/* 249 (˘)*/
    '⁄',					/* 250 (˙)*/
    '€',					/* 251 (˚)*/
    '‹',					/* 252 (¸)*/
    '›',					/* 253 (˝)*/
    'ﬁ',					/* 254 (˛)*/
    'ﬂ' 					/* 255 (ˇ)*/
  };

CONST unsigned char __ctype_toupper_KOI_8 [] =
  {
    '\377',
    '\000',
    '\001',
    '\002',
    '\003',
    '\004',
    '\005',
    '\006',
    '\007',
    '\010',
    '\011',
    '\012',
    '\013',
    '\014',
    '\015',
    '\016',
    '\017',
    '\020',
    '\021',
    '\022',
    '\023',
    '\024',
    '\025',
    '\026',
    '\027',
    '\030',
    '\031',
    '\032',
    '\033',
    '\034',
    '\035',
    '\036',
    '\037',
    '\040',
    '!',
    '"',
    '#',
    '$',
    '%',
    '&',
    '\'',
    '(',
    ')',
    '*',
    '+',
    ',',
    '-',
    '.',
    '/',
    '0',
    '1',
    '2',
    '3',
    '4',
    '5',
    '6',
    '7',
    '8',
    '9',
    ':',
    ';',
    '<',
    '=',
    '>',
    '?',
    '@',
    'A',
    'B',
    'C',
    'D',
    'E',
    'F',
    'G',
    'H',
    'I',
    'J',
    'K',
    'L',
    'M',
    'N',
    'O',
    'P',
    'Q',
    'R',
    'S',
    'T',
    'U',
    'V',
    'W',
    'X',
    'Y',
    'Z',
    '[',
    '\\',
    ']',
    '^',
    '_',
    '`',
    'A',
    'B',
    'C',
    'D',
    'E',
    'F',
    'G',
    'H',
    'I',
    'J',
    'K',
    'L',
    'M',
    'N',
    'O',
    'P',
    'Q',
    'R',
    'S',
    'T',
    'U',
    'V',
    'W',
    'X',
    'Y',
    'Z',
    '{',
    '|',
    '}',
    '~',
    '\177',
    'Ä',					/* 128 (Ä)*/
    'Å',					/* 129 (Å)*/
    'Ç',					/* 130 (Ç)*/
    'É',					/* 131 (É)*/
    'Ñ',					/* 132 (Ñ)*/
    'Ö',					/* 133 (Ö)*/
    'Ü',					/* 134 (Ü)*/
    'á',					/* 135 (á)*/
    'à',					/* 136 (à)*/
    'â',					/* 137 (â)*/
    'ä',					/* 138 (ä)*/
    'ã',					/* 139 (ã)*/
    'å',					/* 140 (å)*/
    'ç',					/* 141 (ç)*/
    'é',					/* 142 (é)*/
    'è',					/* 143 (è)*/
    'ê',					/* 144 (ê)*/
    'ë',					/* 145 (ë)*/
    'í',					/* 146 (í)*/
    'ì',					/* 147 (ì)*/
    'î',					/* 148 (î)*/
    'ï',					/* 149 (ï)*/
    'ñ',					/* 150 (ñ)*/
    'ó',					/* 151 (ó)*/
    'ò',					/* 152 (ò)*/
    'ô',					/* 153 (ô)*/
    'ö',					/* 154 (ö)*/
    'õ',					/* 155 (õ)*/
    'ú',					/* 156 (ú)*/
    'ù',					/* 157 (ù)*/
    'û',					/* 158 (û)*/
    'ü',					/* 159 (ü)*/
    '†',					/* 160 (†)*/
    '°',					/* 161 (°)*/
    '¢',					/* 162 (¢)*/
    '£',					/* 163 (£)*/
    '§',					/* 164 (§)*/
    '•',					/* 165 (•)*/
    '¶',					/* 166 (¶)*/
    'ß',					/* 167 (ß)*/
    '®',					/* 168 (®)*/
    '©',					/* 169 (©)*/
    '™',					/* 170 (™)*/
    '´',					/* 171 (´)*/
    '¨',					/* 172 (¨)*/
    '≠',					/* 173 (≠)*/
    'Æ',					/* 174 (Æ)*/
    'Ø',					/* 175 (Ø)*/
    '∞',					/* 176 (∞)*/
    '±',					/* 177 (±)*/
    '≤',					/* 178 (≤)*/
    '≥',					/* 179 (≥)*/
    '¥',					/* 180 (¥)*/
    'µ',					/* 181 (µ)*/
    '∂',					/* 182 (∂)*/
    '∑',					/* 183 (∑)*/
    '∏',					/* 184 (∏)*/
    'π',					/* 185 (π)*/
    '∫',					/* 186 (∫)*/
    'ª',					/* 187 (ª)*/
    'º',					/* 188 (º)*/
    'Ω',					/* 189 (Ω)*/
    'æ',					/* 190 (æ)*/
    'ø',					/* 191 (ø)*/
    '‡',					/* 192 (¿)*/
    '·',					/* 193 (¡)*/
    '‚',					/* 194 (¬)*/
    '„',					/* 195 (√)*/
    '‰',					/* 196 (ƒ)*/
    'Â',					/* 197 (≈)*/
    'Ê',					/* 198 (∆)*/
    'Á',					/* 199 («)*/
    'Ë',					/* 200 (»)*/
    'È',					/* 201 (…)*/
    'Í',					/* 202 ( )*/
    'Î',					/* 203 (À)*/
    'Ï',					/* 204 (Ã)*/
    'Ì',					/* 205 (Õ)*/
    'Ó',					/* 206 (Œ)*/
    'Ô',					/* 207 (œ)*/
    '',					/* 208 (–)*/
    'Ò',					/* 209 (—)*/
    'Ú',					/* 210 (“)*/
    'Û',					/* 211 (”)*/
    'Ù',					/* 212 (‘)*/
    'ı',					/* 213 (’)*/
    'ˆ',					/* 214 (÷)*/
    '˜',					/* 215 (◊)*/
    '¯',					/* 216 (ÿ)*/
    '˘',					/* 217 (Ÿ)*/
    '˙',					/* 218 (⁄)*/
    '˚',					/* 219 (€)*/
    '¸',					/* 220 (‹)*/
    '˝',					/* 221 (›)*/
    '˛',					/* 222 (ﬁ)*/
    'ˇ',					/* 223 (ﬂ)*/
    '‡',					/* 224 (‡)*/
    '·',					/* 225 (·)*/
    '‚',					/* 226 (‚)*/
    '„',					/* 227 („)*/
    '‰',					/* 228 (‰)*/
    'Â',					/* 229 (Â)*/
    'Ê',					/* 230 (Ê)*/
    'Á',					/* 231 (Á)*/
    'Ë',					/* 232 (Ë)*/
    'È',					/* 233 (È)*/
    'Í',					/* 234 (Í)*/
    'Î',					/* 235 (Î)*/
    'Ï',					/* 236 (Ï)*/
    'Ì',					/* 237 (Ì)*/
    'Ó',					/* 238 (Ó)*/
    'Ô',					/* 239 (Ô)*/
    '',					/* 240 ()*/
    'Ò',					/* 241 (Ò)*/
    'Ú',					/* 242 (Ú)*/
    'Û',					/* 243 (Û)*/
    'Ù',					/* 244 (Ù)*/
    'ı',					/* 245 (ı)*/
    'ˆ',					/* 246 (ˆ)*/
    '˜',					/* 247 (˜)*/
    '¯',					/* 248 (¯)*/
    '˘',					/* 249 (˘)*/
    '˙',					/* 250 (˙)*/
    '˚',					/* 251 (˚)*/
    '¸',					/* 252 (¸)*/
    '˝',					/* 253 (˝)*/
    '˛',					/* 254 (˛)*/
    'ˇ' 					/* 255 (ˇ)*/

  };


CONST struct ctype_ctype_info __ctype_ctype_KOI_8 =
  {
    (unsigned short int *) __ctype_b_KOI_8,
    (unsigned char *) __ctype_tolower_KOI_8,
    (unsigned char *) __ctype_toupper_KOI_8
  };
