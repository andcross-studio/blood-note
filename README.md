# Blood Note

[![BloodPkg](https://bloodpkg.org/badge/andcross-studio/blood-note.svg)](https://bloodpkg.org/pkg/andcross-studio/blood-note/)

![Blood Note: a small typesetter, written in the Blood programming language. Text and a width go in, and lines come out: a paragraph set with a hanging indent.](art/blood-note.png)

A typesetter: styled text and a width go in; lines come out, with where each stretch of text stands. It draws nothing and asks the system nothing. Written in [Blood](https://blood-lang.org), for apps written in Blood.

```
$ ./note-example
A garden wants three things: water,
  a little shade, and someone who
  comes back to look.

               Fern, every third day
             Cactus, once in a while
```

Those are two paragraphs set 36 columns wide by [`example/main.blood`](example/main.blood), one with a hanging indent and one against the right:

```blood
let t = typeset.StyledText { text: text.view_of(), runs: runs.view_of(), styles: styles.view_of(), fonts: fonts.view_of() }
let page = typeset.Layout.new()
page.add(t, typeset.Paragraph { from: 0, to: 1, width: 36.0, line_height: 1 }, [0.0, 2.0])?
for line in page.lines { /* its fragments: which bytes of the text, and where they start */ }
```

> **This is 0.0.x, days old, and will change.** So will Blood, which is before its 1.0. It is written for Blood 0.0.20.

## Try it

You need [Blood 0.0.20](https://github.com/anomalyco/blood#get-started) and Clang 16 or later.

```sh
git clone https://github.com/andcross-studio/blood-note && cd blood-note
blood build example.main -o note-example && ./note-example
```

`./test.sh` runs every test, and this example. They pass on Linux (x86-64) and macOS (Apple silicon). It hasn't been tried on Windows or a phone from here.

## Add it to your project

```sh
blood pkg add github:andcross-studio/blood-note@v0.0.2 --name typeset
```

The package is called `typeset`. It asks for no permissions (`caps: []`).

## What it does

- **Breaks lines** at spaces, hyphens and dashes, and between the letters of Chinese and Japanese by Unicode's rules ([UAX 14](https://www.unicode.org/reports/tr14/)); Korean at its spaces. Keeps a run together when told to (`Run.keep`), and can
  avoid a last line of one word (`Paragraph.fill`).
- **Aligns** to the start, middle or end, with an indent for each line: a first line's step, a hanging line, or text that runs round something.
- **Mixes** styles and objects in one line. An object is a run with a width and no text.
- **Sets text that reads both ways:** paragraphs from the left or the right, with letters ordered by Unicode's rules ([UAX 9](https://www.unicode.org/reports/tr9/)), less what is named below.
- **Answers about lines already set:** the line at a height (`line_at`), the line a letter is on (`line_of`), the letter under a point (`hit`), where a letter stands (`x_at`), and how much text fits a width (`fit`).

**Widths come from a table you give it:** how far each letter moves the pen after each other letter, in the font's own whole units, added up and scaled once. [`tools/table.c`](tools/table.c) makes one from an open font, with HarfBuzz:

```sh
cc tools/table.c -o table $(pkg-config --cflags --libs harfbuzz)
./table MyFont.ttf "every letter your text has" > table.blood
```

A letter the table lacks is an error (`Unmeasured`) and never a guess. One thing is shared out by rough measure: inside a word whose whole width you gave (`Run.w`), where each letter stands (`x_at`, `sides`), as only
the whole is known.

## What it doesn't do yet

- **It doesn't draw, and doesn't shape letters.** It knows no ligatures, and no spacing that three letters or more decide.
- **Adding up letters is wrong for scripts whose letters join or stack.** So a table refuses the letters of Devanagari, Arabic, Syriac, Bengali, Tamil, Thai and every other script not yet checked against HarfBuzz. Give their words widths from a
  shaper (`Run.w`).
- **Hebrew with vowel points needs its words' widths too,** and there nothing warns you: without them, many words come out wrong.
- **It doesn't justify, and never adds a hyphen.**
- **No line breaking for Thai, Lao, Khmer or Burmese,** which needs a dictionary, and no soft hyphens. Chinese, Japanese and Korean are tested on made-up lines, and nobody has yet looked at them on a screen.
- **From UAX 9 it leaves out** embedding controls and paired brackets. In a paragraph from the left it departs from the standard on purpose: only spaces join Hebrew words, so a comma or a number after one keeps its place.
- **A font you ask for by a number or size it hasn't got is the first font,** without a word (`Fonts.style`). Letters are never guessed, but this is.
- **It counts code points,** so a point can land inside an emoji or a letter with its accents.
- **Lines can end elsewhere than a system's or a browser's would,** at hyphens and dashes above all. We haven't shown that they are the same on two platforms.
- **Tables are big:** the square of the number of letters, four bytes each. Making them when an app first starts is slow, so make them when you build it if you can.
- **Its speed hasn't been measured** against anything.

## Beside other tools

Blood's own `ui` sets text too, through the system's fonts, and [blood-layout](https://github.com/adonm/blood-layout) lays out lines as CSS does. Use those if you want text on a screen today. This one is for those who draw their own pages.

## Licence

[CC0 1.0](LICENSE): use it for anything. What came from where is in [LICENSES.md](LICENSES.md). Blood is made by [Anomaly](https://github.com/anomalyco/blood); this isn't part of it, or endorsed by them.
