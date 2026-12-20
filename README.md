![logo](logo.png)

Unlike any other C Unicode library (I think), libuni works from the viewpoint
that a grapheme should be _the_ unit for a character; other libraries work in
terms of Runes (codepoints). See the [Usage](#usage) for implications.

[Usage](#usage) :: [Building](#building) :: [Testing](#testing) :: [Hacking](#hacking)

### Usage
libuni's naming conventions are designed around the standard C string headers. A
quick browse of [_uni.h_](include/uni.h) will expose you to all it's
capabilities. Most functions have safer _\*\_n_ variants to limit the number of
bytes read.

#### Runes and Bytes
While the default representation is in graphemes,  you can still access the
rune level using the _unirune*_ functions. For byte level operations, just use
the standard string functions.

```c
const char* s = "👨🏽‍💻";

strlen(s);     // => 15 (Bytes)
unirunelen(s); // =>  4 (Runes)
unilen(s);     // =>  1 (Grapheme)
```

#### Iteration

Traversing one grapheme at a time:

```c
const char* s = "👨‍👩‍👧‍👦"
for (const char* p = s; p && *p; p = uninext(p))
        printf("%.*s\n", (int)unichrsize(p), p);
// 👨‍👩‍👧‍👦
```

Traversing one rune at a time:

```c
const char* s = "👨‍👩‍👧‍👦"
for (const char* p = s; p && *p; p = unirunenext(p))
        printf("%.*s\n", (int)unirunesize(p), p);
// 👨
// (u+200d not visible)
// 👩
// (u+200d not visible)
// 👧
// (u+200d not visible)
// 👦
```

#### Indexing

```c
const char* s = "a黒👨‍💻b";

const char* g = uniat(s, 2); // grapheme
printf("%.*s\n", (int)unichrsize(p), p);
// 👨‍💻

const char* r = uniruneat(s, 2); // rune
printf("%.*s\n", (int)unirunesize(p), p);
// 👨
```

#### Comparison
Strings are normalised and foldded before being compared so if they are
canonically the same, they match!

```c
unicmp("é", "e\xCC\x81", NULL);         // => 0
unicasecmp("Straße", "STRASSE", NULL);  // => 0
```

Similarly, substrings are also normalised and folded before comparison. The
provided string is _not_ modified.

```c
unistr("cafe\xCC\x81", "é", NULL);  // => !null
unistr("👨🏽‍💻", "👨", NULL); // => null
```

#### Tables
Tables of offsets are supported. These can make lookups significantly faster on
long strings.

```c
const char* s = "a黒👨‍💻b";
unierror_type error;
size_t* table = NULL;
size_t table_len = 0;

unitable(s, &table, &table_len, &error);

if (error == UNIERROR_OK && table_len > 2) {
        const char* r = s + table[2];
    	printf("%.*s\n", (int)unichrsize(r), r);
}

free(table);
```

### Building

#### Meson
Meson is the primary build system. Set up the project with

```
meson setup build
```

Compile with

```
meson compile -C build
```

Install with
```
meson install -C build
```

Both static and dynamic libraries are built this way. If you want just one
type, pass `-Ddefault_library=static` or `-Ddefault_library=shared` to the
Meson setup.

If you don't like Meson, you might want to try
[muon](https://github.com/muon-build/muon)! The commands will be a bit
different though..

#### Manually
For a static library (tweak as much as your compiler needs)

```
cc -std=c89 -Iinclude -c source/uni.c
cc -std=c99 -Iinclude -Ivendor/utf8proc -c source/backend_utf8proc.c
cc -std=c99 -c vendor/utf8proc/utf8proc.c

ar rcs libuni.a uni.o backend_utf8proc.o utf8proc.o
```

To build a dynamic library, add something like `-fPIC`, and link the object
files

```
# BSDs and Linux
cc -shared -o libuni.so uni.o backend_utf8proc.o utf8proc.o

# macOS
cc -dynamiclib -o libuni.dylib uni.o backend_utf8proc.o utf8proc.o
```

#### Other Platforms
To override the automatic `unirune` type selection, you can define
`UNI_LEAST_U32` to provide a type that is at least 32 bits wide (and
`UNI_LEAST_U32_HEADER` if a separate header is also needed)

### Testing

**libuni is untested on Windows!**

```sh
meson test -C build
```

### Hacking

If your platform doesn't compile utf8proc nicely or there is some alternative
Unicode processing library you want to use, you can easily add a new backend.
All you have to do is create a new `backend_[library-name].c` file, then
implement (see [_source/backend.h_](source/backend.h))

```c
size_t backend_next_grapheme(const char* s, size_t len);
size_t backend_next_rune(const char* s, size_t n);
size_t backend_rune_dec(const char* s, size_t n, unirune* rune);
size_t backend_rune_enc(char* s, size_t n, unirune rune);
int backend_valid_utf8(const char* s, size_t n);
char* backend_casefold(const char* s, size_t n, unierror_type* error);
char* backend_normalise(const char* s, size_t n, uninorm_type form, unierror_type* error);
```

