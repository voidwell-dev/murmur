# Murmur

A stethoscope for your logs. Pipe one in and it becomes quiet music. Errors are the only thing allowed to sound wrong, so you can hear a bug from another window.

Written in [Blood](https://github.com/anomalyco/blood).

```sh
bun dev 2>&1 | murmur
```

The log still prints as usual.

## What you're hearing

- **Heartbeat:** the stream is open.
- **Plucked notes:** log lines. The same kind of line always plays the same note, because numbers are ignored. They all come from A minor pentatonic, where any order sounds fine.
- **Sour notes:** a line that looks like an error, played with the notes that scale leaves out.
- **Flatline:** the stream ended.

Murmur plays at most three notes per beat, however fast the log scrolls. An error always gets through. It finds errors by looking for words such as `error`, `panic` and `failed`, so it can be fooled.

## Build

You need macOS and [Blood 0.0.19](https://github.com/anomalyco/blood/releases/tag/v0.0.19).

```sh
git clone https://github.com/voidwell-dev/murmur.git
cd murmur
blood pkg fetch
blood build -o ./murmur
```

## Turn a log into a track

```sh
murmur --wav night.wav < night.log
```

## Themes

```sh
murmur --cue vampire
murmur --cue coroner
murmur --cue beetleblood
murmur --cue strike
```

A theme stops the music in every running Murmur, leaves a moment of silence, then plays. `strike` is the exception: it's a single sour note on top. Add `--wav FILE` to save one instead.

Set `MURMUR_CUES=1` in your shell and [Coroner](https://github.com/voidwell-dev/coroner) and [Beetleblood](https://github.com/voidwell-dev/beetleblood) play their themes when they show up. It's off by default because one of them is a pipe organ.

## Development

```sh
blood test
blood check
blood lint murmur
```

`speaker.c` is the small bridge to macOS audio. Everything else is Blood.

## License

[MIT](LICENSE)
