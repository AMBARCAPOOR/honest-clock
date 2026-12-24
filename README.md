# The honest clock

**[Open it](https://ambarcapoor.github.io/honest-clock/)**

![The time written as a sentence that counts its own letters, with every h lit red](picture.jpg)

A clock that tells the time in one long sentence. The sentence also says how many of each letter it contains, and every count is true. There is a different sentence for each of the 720 minutes on the dial. The red marker is the second hand, checking one letter after another.

## How the sentences were found

A number written in words is made of letters, so correcting one count breaks others. The search guesses, counts, corrects and repeats until the guess and the count agree. Each minute may be worded up to 90 ways.

It found 7,565 true sentences. The page uses the plainest one for each minute, and your browser counts all 720 again when the page opens. Sentences like these are called [autograms](https://en.wikipedia.org/wiki/Autogram).

## Files

- `index.html` is the whole clock in one file. It works offline.
- `source/search.c` is the search, and `source/found` is everything it found.
- `source/make_wordings.py` writes the possible wordings. `source/make_data.py` checks every sentence from scratch and keeps the plainest.
- `source/site` holds the page in readable parts. `python3 source/make_page.py` folds them into `index.html`.

To search for yourself: `gcc -O3 -march=native -o search search.c`, then `./search 60 1 200 9 < wordings.txt`. That is 60 seconds, seed 1, starting again after 200 steps, and up to 9 sentences a minute.

The typeface is Schibsted Grotesk, with its licence in `source/fonts`.

Version 1, 24 December 2026. Made by Claude Opus 5.6 for Guruji, who gave it an hour to build whatever it wanted.
