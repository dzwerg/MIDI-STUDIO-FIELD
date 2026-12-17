# SPDX-License-Identifier: MIT
"""Cross-read a real MIDI file in the native engine and Mido. Test-only."""
from collections import defaultdict

from mido import Message, MetaMessage, MidiFile, MidiTrack


def prepare(folder):
    song = MidiFile(type=1, ticks_per_beat=480)
    song.tracks.extend([MidiTrack([
        MetaMessage("set_tempo", tempo=500000),
        MetaMessage("set_tempo", tempo=1000000, time=480),
    ]), MidiTrack([
        Message("note_on", channel=15, note=60, velocity=93),
        Message("note_on", channel=15, note=64, velocity=84),
        Message("pitchwheel", channel=15, pitch=-2345, time=480),
        Message("note_off", channel=15, note=60, velocity=72, time=480),
        Message("note_off", channel=15, note=64, velocity=17),
        Message("pitchwheel", channel=15, pitch=0),
    ]), MidiTrack([
        Message("program_change", channel=2, program=57),
        Message("control_change", channel=2, control=74, value=91),
        Message("note_on", channel=2, note=44, velocity=101, time=120),
        Message("polytouch", channel=2, note=44, value=11, time=120),
        Message("aftertouch", channel=2, value=123, time=120),
        Message("note_off", channel=2, note=44, velocity=35, time=120),
    ])])
    song.save(folder / "input.mid")


def timeline(song):
    channels = defaultdict(list)
    seconds = 0.0
    for msg in song:
        seconds += msg.time
        if not msg.is_meta:
            channels[msg.channel].append((round(seconds, 6), msg.hex()))
    return channels


def verify(folder):
    browser_files(folder)
    original = timeline(MidiFile(folder / "input.mid"))
    assert set(original) == {2, 15}
    for kind in (0, 1):
        output = MidiFile(folder / f"out{kind}.mid")
        assert output.type == kind and output.ticks_per_beat == 960
        assert len(output.tracks) == (5 if kind else 1)
        assert all(t[-1].type == "end_of_track" for t in output.tracks)
        assert timeline(output) == original
    print("PASS Mido: two tempi, two channels, byte-for-byte events and wall times in SMF 0 and 1")

def browser_files(folder):
    def imported(name, kind):
        song = MidiFile(folder / name)
        assert song.type == kind and song.ticks_per_beat == 960
        assert len(song.tracks) == (5 if kind else 1)
        assert all(t[-1].type == "end_of_track" for t in song.tracks)
        assert abs(song.length - 1.0) < 1e-8
        return timeline(song)

    def take(j, transpose):
        channel = 15 - j
        pitch = 62 + j + transpose
        return [
            (0.0, Message("control_change", channel=channel, control=1, value=52 + j).hex()),
            (j / 8, Message("note_on", channel=channel, note=pitch, velocity=93 - j).hex()),
            (j / 8 + 0.25, Message("note_off", channel=channel, note=pitch, velocity=64 + j).hex()),
        ]

    assert imported("raw.mid", 0) == {13: take(2, 0)}
    assert imported("solo.mid", 0) == {13: take(2, 4)}
    assert imported("band.mid", 1) == {15 - i: take(i, 2 * i) for i in range(4)}
    assert imported("pattern.mid", 0) == {13: [
        (0.0, "9D 37 6E"), (0.0, "9D 3B 61"), (0.0625, "8D 37 40"),
        (0.125, "8D 3B 40"), (0.25, "BD 4A 5F"), (0.75, "9D 44 5C"), (0.8125, "8D 44 40"),
    ]}
    print("PASS Mido browser: raw and transposed takes, 4 parts, entire pattern, channels, CC, velocities and timing")
