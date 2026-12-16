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
    original = timeline(MidiFile(folder / "input.mid"))
    assert set(original) == {2, 15}
    for kind in (0, 1):
        output = MidiFile(folder / f"out{kind}.mid")
        assert output.type == kind and output.ticks_per_beat == 960
        assert len(output.tracks) == (5 if kind else 1)
        assert all(t[-1].type == "end_of_track" for t in output.tracks)
        assert timeline(output) == original
    print("PASS Mido: two tempi, two channels, byte-for-byte events and wall times in SMF 0 and 1")
