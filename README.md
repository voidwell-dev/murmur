# Murmur

A stethoscope for your logs. Hear requests come in, recognize a stuck loop by ear, and catch an error from another window. Written in [Blood](https://github.com/anomalyco/blood).

```sh
bun dev 2>&1 | murmur
```

**[▶ Play the last seven seconds of a perfectly healthy server](https://raw.githubusercontent.com/voidwell-dev/murmur/main/docs/storefront.wav)** · 7.2 s · WAV

![Murmur turns storefront requests into a rising melody. Three health checks repeat C5, then an error breaks the scale and the stream flatlines](docs/murmur.png)

Hear those three high notes in a row? Each one is a health check.

They all passed.

## Play the demo

You'll need macOS, [Blood 0.0.19](https://github.com/anomalyco/blood/releases/tag/v0.0.19), and the [build prerequisites](https://github.com/anomalyco/blood/tree/v0.0.19#get-started).

```sh
git clone https://github.com/voidwell-dev/murmur.git
cd murmur
blood pkg fetch
blood build -o ./murmur
./murmur --demo
```

Watch the dots as you listen. Each row shows the pitch that Murmur picked for that log line. Run `./murmur --demo --wav storefront.wav` to save the performance in silence.

[Coroner](https://github.com/voidwell-dev/coroner) has the autopsy. The next entry in the score would have been `EADDRINUSE`.

## Listen to your own logs

Put `murmur` on your `PATH` or use `./murmur` in the build directory.

```sh
bun dev 2>&1 | murmur               # Hear stdout and stderr
tail -f server.log | murmur         # Listen to a running server
murmur --wav night.wav < night.log  # Give the night shift an album
```

Live mode passes your log through to stdout as it arrives. Only the demo prints a score. Set `NO_COLOR=1` for a monochrome score.

| If you hear | It means |
| --- | --- |
| A low double beat | The stream is open, even if nothing has arrived lately. |
| A pluck and a faint echo | A log line arrived. Ordinary lines play notes from A minor pentatonic. |
| The same phrase over and over | A pattern is repeating. You may have written a very catchy retry loop. |
| B♭ and E♭ together | A line matched an error word such as `panic`, `failed`, or `error`. |
| One long, high note | The stream closed. This also happens when you reach the end of a file. |

## Why does a 500 sound like a 200?

Murmur skips digits when it picks a pitch. Otherwise every timestamp, request ID, and response time would change the tune.

```text
GET /health 200         C5
GET /health 500         C5
error: GET /health 500  B♭3 + E♭4
```

If you want a failed health check to sound wrong, have your logger say what's wrong. Murmur recognizes words. It doesn't know HTTP.

Live playback fits up to three ordinary pitches into each 150 ms step. An error still gets through when the chord is full. In a WAV recording of a log, each line gets its own step at 100 BPM.

## Who gave Beetleblood a pipe organ?

We did.

| Play it | Listen first |
| --- | --- |
| `murmur --cue strike` | [One wrong chord](https://raw.githubusercontent.com/voidwell-dev/murmur/main/docs/strike.wav) |
| `murmur --cue vampire` | [Something coming down the stairs](https://raw.githubusercontent.com/voidwell-dev/murmur/main/docs/vampire.wav) |
| `murmur --cue coroner` | [A bell tolling twice](https://raw.githubusercontent.com/voidwell-dev/murmur/main/docs/coroner.wav) |
| `murmur --cue beetleblood` | [Four seconds of very expensive church](https://raw.githubusercontent.com/voidwell-dev/murmur/main/docs/beetleblood.wav) |

A strike plays over the log. The other cues hush running Murmur sessions, wait half a second, then make their entrance. Add `--wav FILE` to any cue to save just the music.

To let [Coroner](https://github.com/voidwell-dev/coroner) ring the bell and [Beetleblood](https://github.com/voidwell-dev/beetleblood) play the organ, put Murmur on your `PATH` and run `export MURMUR_CUES=1` in your shell. Use `unset MURMUR_CUES` to restore the peace.

## Development

The [synth](music.blood) generates every sound at 48 kHz. The [demo](demo.blood) sends its log lines through the same synth. A [small C bridge](speaker.c) feeds the samples to macOS Audio Queue Services.

```sh
blood test
blood check
blood lint murmur
```

## License

[MIT](LICENSE) © 2026 Lucas de Bona Sartor.
