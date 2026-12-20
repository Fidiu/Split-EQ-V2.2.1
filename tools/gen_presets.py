#!/usr/bin/env python3
# usage: python3 tools/gen_presets.py out.inc   (validates, then writes the C++ rows that go into Source/DSP/FactoryPresets.h)
# Fidiu Split EQ V2.1.0 - factory preset library. Every preset is authored here (numbers chosen per genre / role), validated, then emitted as C++.
# Transient = attacks / clicks / consonants. Tonal = body / sustain / harmonics. Q values are the DISPLAYED Q (the plug-in's knob).
import math, sys, re, json
from collections import OrderedDict

SRC = dict(general=0, drums=1, vocals=2, bass=3, acoustic=4, piano=5, perc=6, dist=7, strings=8, lead=9, pad=10, horn=11, hornsec=12, wood=13)
ST = dict(S='Stereo', M='Mid', Sd='Side', PW='PanWidth')

def B(kind, f, q=1.0, tg=0.0, ng=0.0, st='S', w=100, slope=1, dyn=None, pan=0.0, tst=None):   # pan: -100..100 (PanWidth mode); tst = (mode, pan, width): a separate stereo setting for the Tonal stream
    return dict(kind=kind, f=float(f), q=float(q), tg=float(tg), ng=float(ng), st=st, w=float(w), slope=int(slope), dyn=dyn, pan=float(pan), tst=tst)
def D(thr, ratio, rng, streams=3, expand=False, sc=(1, 1)):   # streams: 1 transient, 2 tonal, 3 both; sc = (scSource 0 All/1 Split/2 External, scScope 0 Broadband/1 In-band)
    return dict(thr=float(thr), ratio=float(ratio), rng=float(rng), streams=streams, expand=expand, sc=sc)
def LC(f, slope=2): return B('lc', f, slope=slope)
def HC(f, slope=1): return B('hc', f, slope=slope)
def LCs(f, slope=1): return B('lc', f, slope=slope, st='Sd')   # low cut on the Side only: bass stays mono

PRESETS = []   # (category, item, src, sep, dec, sens, bands, kind)  kind: master / mix / role / fix / s808 / voice
def add(cat, item, src, sep, dec, bands, kind, sens=0):
    PRESETS.append(dict(cat=cat, item=item, src=SRC[src], sep=float(sep), dec=float(dec), sens=float(sens), bands=bands, kind=kind))

# ============================================================================ GENRE PARAMETERS
# lc: (Hz, slope idx)   side: Side low-cut Hz   sub: (Hz, tonal dB, transient dB)   mud: (Hz, Q, tonal dB)   pres: (Hz, transient dB, tonal dB)   air: (Hz, transient dB, tonal dB)
# punch: (Hz, transient dB) kick / bass-drum weight on a mix bus
G = OrderedDict()
G['EDM']                  = dict(lc=(25, 3), side=120, sub=(55, .6, .3), mud=(260, 1.1, -.8), pres=(3200, .8, 0), air=(11000, .6, 1.0), sep=45, dec=45, punch=(58, 1.8), msep=62, mdec=34)
G['Techno & Bass']        = dict(lc=(22, 3), side=100, sub=(48, .8, .2), mud=(220, 1.1, -1.0), pres=(2500, .7, 0), air=(10000, .4, .6), sep=42, dec=50, punch=(52, 1.4), msep=60, mdec=38)
G['Drum & Bass']          = dict(lc=(28, 3), side=110, sub=(52, .6, .3), mud=(300, 1.2, -1.0), pres=(3500, 1.0, 0), air=(12000, .8, 1.0), sep=48, dec=38, punch=(60, 1.6), msep=66, mdec=28)
G['Dubstep & Future Bass'] = dict(lc=(22, 3), side=100, sub=(45, .8, 0), mud=(240, 1.1, -1.2), pres=(2800, .6, .3), air=(10000, 0, 1.2), sep=45, dec=48, punch=(50, 1.0), msep=58, mdec=40)
G['Trance']               = dict(lc=(28, 3), side=120, sub=(60, .5, .2), mud=(250, 1.1, -.8), pres=(4000, .6, 0), air=(12000, .5, 1.2), sep=42, dec=50, punch=(60, 1.6), msep=60, mdec=36)
G['Afro & Amapiano']      = dict(lc=(24, 2), side=110, sub=(50, .8, 0), mud=(280, 1.1, -.8), pres=(2200, .6, .4), air=(10000, .5, .8), sep=48, dec=42, punch=(55, 1.4), msep=60, mdec=36)
G['Hip-Hop & Trap']       = dict(lc=(22, 3), side=100, sub=(45, .8, .3), mud=(250, 1.1, -1.2), pres=(3000, .8, .4), air=(11000, 0, .8), sep=50, dec=42, punch=(60, 1.5), msep=62, mdec=34)
G['R&B & Soul']           = dict(lc=(28, 2), side=120, sub=(60, .5, 0), mud=(300, 1.0, -.6), pres=(3000, .3, .6), air=(10000, 0, 1.0), sep=40, dec=55, punch=(65, 1.0), msep=54, mdec=44)
G['Pop']                  = dict(lc=(28, 3), side=130, sub=(60, .4, 0), mud=(280, 1.1, -.8), pres=(3500, .8, .5), air=(12000, .6, 1.2), sep=44, dec=45, punch=(70, 1.2), msep=58, mdec=38)
G['Reggaeton & Latin']    = dict(lc=(25, 3), side=110, sub=(50, .8, 0), mud=(250, 1.1, -.8), pres=(3000, 1.0, .4), air=(11000, .4, .8), sep=48, dec=40, punch=(58, 1.6), msep=62, mdec=32)
G['Rock & Metal']         = dict(lc=(30, 3), side=140, sub=(70, .4, 0), mud=(350, 1.0, -1.0), pres=(3500, .8, .5), air=(10000, .4, .6), sep=40, dec=38, punch=(90, 1.6), msep=56, mdec=30)
G['Acoustic & Jazz']      = dict(lc=(28, 2), side=150, sub=(80, .3, 0), mud=(300, .9, -.5), pres=(3000, 0, .5), air=(12000, 0, .8), sep=35, dec=60, punch=(100, .8), msep=48, mdec=50)
G['Lo-fi & Chill']        = dict(lc=(30, 2), side=140, sub=(70, .3, .2), mud=(300, 1.0, -.5), pres=(2000, 0, .4), air=(12000, 0, -1.0), sep=38, dec=65, punch=(80, 1.0), msep=52, mdec=58)
G['Synthwave']            = dict(lc=(26, 3), side=110, sub=(55, .6, 0), mud=(260, 1.1, -.8), pres=(3000, .8, 0), air=(11000, .4, 1.0), sep=45, dec=55, punch=(58, 1.4), msep=58, mdec=44)
G['Cinematic']            = dict(lc=(24, 2), side=100, sub=(40, .5, 0), mud=(250, .9, -.4), pres=(3000, 0, .4), air=(12000, 0, .8), sep=30, dec=80, punch=(55, .6), msep=44, mdec=70)
G['Romanian Music']       = dict(lc=(28, 2), side=130, sub=(70, .4, 0), mud=(300, 1.0, -.8), pres=(2800, .5, .8), air=(10000, 0, .8), sep=38, dec=55, punch=(90, 1.0), msep=50, mdec=46)

# ============================================================================ MASTER (3 variants) and MIX BUS (3 variants) FOR EVERY GENRE
def master_bands(g, v):
    lcf, lcs = g['lc']; sf, sn, st_ = g['sub']; mf, mq, mn = g['mud']; pf, pt, pn = g['pres']; af, at, an = g['air']
    b = [LC(lcf, lcs), LCs(g['side'], 1)]
    if v == 'Transparent':
        b += [B('bell', sf, 1.0, st_, sn), B('bell', mf, mq, 0, mn), B('bell', pf, .9, pt, pn), B('hs', af, 1.0, at, an)]
    elif v == 'Glue':   # a touch of warmth + the low-mid mud is only pulled down when it builds up (dynamic on the Tonal stream)
        b += [B('ls', 110, 1.0, 0, .5), B('bell', sf, 1.0, st_ * .6, sn * .8),
              B('bell', mf, mq, 0, mn * .5, dyn=D(-26, 2.0, 2.2, streams=2)), B('bell', pf, .9, pt * .8, pn * .8), B('hs', af, 1.0, at * .8, an * .9)]
    else:               # Modern Bright: more presence and air, with the harsh zone watched dynamically
        b += [B('bell', mf, mq, 0, mn), B('bell', pf, .9, pt * 1.5, pn * 1.2),
              B('bell', min(pf * 1.5, 7000), 1.6, 0, 0, dyn=D(-30, 2.5, 2.0, streams=2)), B('hs', af, 1.0, at * 1.5, an * 1.4)]
    return b
for gn, g in G.items():
    add(gn, 'Master - Transparent', 'general', g['sep'] - 5, g['dec'], master_bands(g, 'Transparent'), 'master')
    add(gn, 'Master - Glue', 'general', g['sep'] + 8, g['dec'] - 4, master_bands(g, 'Glue'), 'master')
    add(gn, 'Master - Modern Bright', 'general', g['sep'] + 12, g['dec'] - 6, master_bands(g, 'Bright'), 'master')

def mix_bands(g, v):
    lcf, lcs = g['lc']; sf, sn, st_ = g['sub']; mf, mq, mn = g['mud']; pf, pt, pn = g['pres']; af, at, an = g['air']; pu, pg = g['punch']
    b = [LC(max(18, lcf - 4), 2)]
    if v == 'Subtle':
        b += [B('bell', pu, 1.1, pg * .8, -.3), B('bell', mf, mq, 0, mn * 1.8), B('bell', pf, .9, pt * 1.6, pn * 1.2), B('hs', af, 1.0, at * 1.4 + .3, an * 1.2)]
    elif v == 'Punchy':   # sharper split: attacks forward, low-mid sustain trimmed only when it piles up
        b += [B('bell', pu, 1.2, pg * 1.5, -.6), B('bell', mf, mq + .2, 0, -1.0, dyn=D(-22, 2.5, 3.0, streams=2)),
              B('bell', pf * .85, 1.0, pt * 2.2 + .6, -.3), B('bell', pf * 2.6, 1.2, 1.0, 0), B('hs', af, 1.0, at * 1.4 + .4, an)]
    else:                 # Wide: the Side channel gets presence and air, the Mid keeps the weight, bass stays mono
        b += [LCs(max(90, g['side'] - 20), 2), B('bell', pu, 1.1, pg * .6, .4, st='M'), B('bell', mf, mq, 0, mn * 1.6),
              B('bell', 2600, .9, .8, 1.0, st='Sd'), B('hs', 9000, 1.0, 1.2, 1.5, st='Sd')]
    return b
for gn, g in G.items():
    add(gn, 'Mix Bus - Subtle', 'general', g['msep'] - 8, g['mdec'] + 4, mix_bands(g, 'Subtle'), 'mix')
    add(gn, 'Mix Bus - Punchy', 'general', g['msep'] + 6, g['mdec'] - 6, mix_bands(g, 'Punchy'), 'mix')
    add(gn, 'Mix Bus - Wide', 'general', g['msep'], g['mdec'], mix_bands(g, 'Wide'), 'mix')

# ============================================================================ ROLE ARCHETYPES (numbers per genre)
def kick(lc=28, body=(55, 2.0), box=(320, -2.5), click=(3200, 2.5), air=1.0, bq=1.2):
    return [LC(lc, 3), B('bell', body[0], bq, .5, body[1]), B('bell', box[0], 1.4, 0, box[1]), B('bell', click[0], 1.0, click[1], 0), B('hs', 8000, 1.0, air, 0)]
def snare(lc=140, body=(210, 1.2), ring=(750, -1.5), crack=(3800, 2.0), air=1.5):
    return [LC(lc, 2), B('bell', body[0], 1.2, 0, body[1]), B('bell', ring[0], 2.0, 0, ring[1]), B('bell', crack[0], .9, crack[1], 0), B('hs', 10000, 1.0, air, .6)]
def hats(lc=500, harsh=(3500, -1.5), air=(9000, 2.0)):
    return [LC(lc, 3), B('bell', harsh[0], 1.0, 0, harsh[1]), B('hs', air[0], 1.0, air[1], .5)]
def drumbus(lc=30, punch=(60, 1.8), mud=(300, -1.5), click=(3500, 1.8), air=1.2, dyn=False):
    return [LC(lc, 2), B('bell', punch[0], 1.1, punch[1], -.5), B('bell', mud[0], 1.2, 0, mud[1], dyn=D(-24, 2.5, 2.5, streams=2) if dyn else None), B('bell', click[0], .9, click[1], 0), B('hs', 10000, 1.0, air, 0)]
def bassinst(lc=30, body=(55, 1.5), mud=(190, -1.5), pres=(900, 1.0, 1.0), lp=8000):
    return [LC(lc, 3), B('bell', body[0], 1.0, 0, body[1]), B('bell', mud[0], 1.4, 0, mud[1]), B('bell', pres[0], 1.2, pres[1], pres[2]), HC(lp, 2)]
def lead(lc=150, mud=(350, -1.5), pres=(2800, 1.5, 1.0), air=(10000, 1.0, .8)):
    return [LC(lc, 3), B('bell', mud[0], 1.0, 0, mud[1]), B('bell', pres[0], 1.0, pres[1], pres[2]), B('hs', air[0], 1.0, air[1], air[2])]
def pad(lc=120, mud=(300, -2.0), body=(1500, .8), air=(9000, 1.5), side=(4000, 1.2)):
    return [LC(lc, 2), B('bell', mud[0], .9, 0, mud[1]), B('bell', body[0], .8, 0, body[1]), B('hs', air[0], 1.0, 0, air[1]), B('bell', side[0], .9, 0, side[1], st='Sd')]
def vocal(lc=90, mud=(250, -1.5), pres=(3200, 1.2, 1.5), sib=(6500, 4.0), air=(12000, 1.5)):
    return [LC(lc, 2), B('bell', mud[0], 1.2, 0, mud[1]), B('bell', pres[0], 1.0, pres[1], pres[2]), B('bell', sib[0], 2.5, 0, 0, dyn=D(-28, 4.0, sib[1], streams=3)), B('hs', air[0], 1.0, 0, air[1])]
def acoustic(lc=90, boom=(110, -1.5), body=(250, -1.5), pres=(3000, 1.5, 1.2), air=(11000, 1.0)):
    return [LC(lc, 2), B('bell', boom[0], 1.0, 0, boom[1]), B('bell', body[0], 1.2, 0, body[1]), B('bell', pres[0], 1.0, pres[1], pres[2]), B('hs', air[0], 1.0, air[1], .6)]
def keys(lc=80, mud=(280, -1.5), body=(900, .8), pres=(3200, .8, 1.0), air=(10000, 1.0)):
    return [LC(lc, 2), B('bell', mud[0], 1.1, 0, mud[1]), B('bell', body[0], 1.0, 0, body[1]), B('bell', pres[0], 1.0, pres[1], pres[2]), B('hs', air[0], 1.0, 0, air[1])]
def dist(lc=90, hc=9000, mud=(300, -2.0), body=(800, 1.2), bite=(2600, 1.5, -.5), fizz=(6200, -2.0)):
    return [LC(lc, 3), B('bell', mud[0], 1.0, 0, mud[1]), B('bell', body[0], 1.0, 0, body[1]), B('bell', bite[0], 1.0, bite[1], bite[2]), B('bell', fizz[0], 1.6, 0, fizz[1], dyn=D(-26, 3.0, 3.0, streams=2)), HC(hc, 2)]
def perc(lc=300, body=(900, 1.0), snap=(4500, 2.0), air=(10000, 1.5)):
    return [LC(lc, 2), B('bell', body[0], 1.0, 0, body[1]), B('bell', snap[0], 1.0, snap[1], 0), B('hs', air[0], 1.0, air[1], 0)]
def orch(lc=80, mud=(300, -1.5), body=(900, .8), pres=(3000, 0, 1.0), air=(11000, 1.2)):
    return [LC(lc, 2), B('bell', mud[0], .9, 0, mud[1]), B('bell', body[0], .8, 0, body[1]), B('bell', pres[0], .9, pres[1], pres[2]), B('hs', air[0], 1.0, 0, air[1])]

R = lambda cat, item, src, sep, dec, bands: add(cat, item, src, sep, dec, bands, 'role')

# ---- EDM
c = 'EDM'
R(c, 'Kick - Four on the Floor', 'drums', 80, 22, kick(28, (55, 2.0), (320, -2.5), (3200, 2.5), 1.0))
R(c, 'Clap & Snare', 'drums', 78, 24, snare(150, (220, 1.2), (700, -1.5), (3800, 2.0), 1.5))
R(c, 'Hats & Percussion', 'perc', 85, 16, hats(500, (3500, -1.5), (9000, 2.0)))
R(c, 'Offbeat Bass', 'bass', 70, 40, bassinst(30, (55, 1.5), (180, -1.5), (900, 1.0, 1.0), 8000))
R(c, 'Pluck & Lead', 'lead', 75, 28, lead(150, (350, -1.5), (2800, 1.5, 1.0), (10000, 1.0, .8)))
R(c, 'Pad & Atmosphere', 'pad', 52, 90, pad(120, (300, -2.0), (1500, .8), (9000, 1.5), (4000, 1.2)))
R(c, 'Vocal Topline', 'vocals', 62, 50, vocal(90, (250, -1.5), (3200, 1.2, 1.5), (6500, 4.0), (12000, 1.5)))
# ---- Techno & Bass
c = 'Techno & Bass'
R(c, 'Kick - Rumble', 'drums', 78, 28, kick(24, (48, 2.2), (280, -2.0), (2800, 2.0), .5, 1.0))
R(c, 'Kick - Hard Techno', 'drums', 84, 20, kick(30, (60, 1.6), (350, -2.5), (3500, 3.0), 1.5, 1.2))
R(c, 'Reese Bass', 'bass', 62, 70, [LC(28, 3), B('bell', 50, 1.0, 0, 1.2), B('bell', 220, 1.4, 0, -2.0), B('bell', 900, 1.0, .5, 1.0), B('bell', 2200, 1.2, 0, -1.5), LCs(120, 2), HC(9000, 2)])
R(c, 'Sub Bass', 'bass', 58, 80, [LC(24, 4), B('bell', 45, .9, 0, 1.0), B('bell', 140, 1.3, 0, -1.5), HC(500, 3), LCs(100, 2)])
R(c, 'Percussion Loop', 'perc', 82, 18, perc(250, (900, -1.0), (5000, 2.0), (11000, 1.5)))
R(c, 'Stab & Chord', 'lead', 72, 34, lead(180, (400, -2.0), (2200, 1.2, 1.0), (9000, .8, .8)))
R(c, 'Atmosphere', 'pad', 50, 100, pad(140, (350, -2.0), (1200, .6), (8000, 1.2), (3500, 1.5)))
# ---- Drum & Bass
c = 'Drum & Bass'
R(c, 'Kick', 'drums', 80, 20, kick(32, (60, 1.8), (300, -2.5), (3000, 2.5), 1.0))
R(c, 'Snare - Punchy', 'drums', 82, 22, snare(160, (200, 1.0), (650, -2.0), (4200, 2.5), 2.0))
R(c, 'Breakbeat Bus', 'drums', 74, 26, drumbus(35, (65, 1.5), (320, -1.5), (3800, 2.0), 1.5, True))
R(c, 'Reese Bass', 'bass', 60, 70, [LC(30, 3), B('bell', 52, 1.0, 0, 1.2), B('bell', 200, 1.4, 0, -2.0), B('bell', 1000, 1.0, .6, 1.2), B('bell', 2500, 1.2, 0, -1.5), LCs(120, 2), HC(10000, 2)])
R(c, 'Sub', 'bass', 56, 80, [LC(26, 4), B('bell', 48, .9, 0, 1.0), B('bell', 150, 1.3, 0, -1.5), HC(400, 3), LCs(100, 2)])
R(c, 'Neuro Bass', 'bass', 66, 50, [LC(35, 3), B('bell', 60, 1.0, 0, .8), B('bell', 260, 1.4, 0, -2.0), B('bell', 1400, 1.2, .8, 1.5, dyn=D(-26, 3.0, 3.0, streams=2)), B('bell', 3800, 1.4, 0, -2.0), HC(12000, 2)])
R(c, 'Pad & Atmosphere', 'pad', 50, 95, pad(130, (320, -2.0), (1300, .7), (9000, 1.4), (3800, 1.3)))
# ---- Dubstep & Future Bass
c = 'Dubstep & Future Bass'
R(c, 'Growl Bass', 'bass', 62, 55, [LC(32, 3), B('bell', 70, 1.0, 0, .8), B('bell', 250, 1.4, 0, -2.5), B('bell', 1100, 1.1, 1.0, 1.5), B('bell', 4000, 1.4, 0, -2.0, dyn=D(-24, 3.0, 3.0, streams=2)), HC(13000, 2)])
R(c, 'Sub', 'bass', 56, 85, [LC(24, 4), B('bell', 42, .9, 0, 1.0), B('bell', 130, 1.3, 0, -1.5), HC(350, 3), LCs(100, 2)])
R(c, 'Supersaw Lead', 'lead', 68, 40, lead(180, (400, -2.0), (3000, 1.0, 1.2), (11000, 1.2, 1.5)))
R(c, 'Vocal Chop', 'vocals', 66, 38, vocal(150, (300, -2.0), (3500, 1.5, 1.5), (7000, 5.0), (13000, 2.0)))
R(c, 'Snare & Clap', 'drums', 80, 22, snare(170, (230, 1.0), (800, -2.0), (4000, 2.5), 2.0))
R(c, 'Kick', 'drums', 78, 24, kick(30, (52, 1.8), (330, -2.5), (3000, 2.5), 1.0))
R(c, 'Chord & Pluck', 'pad', 56, 70, pad(160, (320, -2.0), (1800, 1.0), (10000, 1.8), (4500, 1.5)))
# ---- Trance
c = 'Trance'
R(c, 'Kick', 'drums', 80, 22, kick(28, (58, 2.0), (310, -2.5), (3300, 2.5), 1.2))
R(c, 'Rolling Bass', 'bass', 68, 38, bassinst(32, (58, 1.2), (200, -1.5), (1000, .8, 1.0), 6000))
R(c, 'Supersaw Lead', 'lead', 70, 36, lead(200, (400, -2.0), (3500, 1.0, 1.2), (12000, 1.2, 1.5)))
R(c, 'Pluck', 'lead', 76, 26, lead(180, (350, -1.5), (3000, 2.0, 1.0), (10000, 1.0, .8)))
R(c, 'Pad & Strings', 'pad', 50, 95, pad(130, (300, -2.0), (1600, .8), (10000, 1.5), (4200, 1.4)))
R(c, 'Vocal', 'vocals', 60, 52, vocal(100, (260, -1.5), (3400, 1.0, 1.6), (6800, 4.0), (13000, 1.8)))
R(c, 'Hats & Percussion', 'perc', 84, 16, hats(600, (4000, -1.5), (10000, 2.0)))
# ---- Afro & Amapiano
c = 'Afro & Amapiano'
R(c, 'Log Drum', 'perc', 76, 34, [LC(50, 2), B('bell', 95, 1.1, .5, 1.5), B('bell', 260, 1.4, 0, -2.0), B('bell', 1200, 1.2, 1.5, .8), HC(9000, 2)])
R(c, 'Kick', 'drums', 76, 26, kick(30, (52, 1.8), (300, -2.0), (2800, 2.0), .8))
R(c, 'Amapiano Bass', 'bass', 64, 60, [LC(26, 3), B('bell', 50, 1.0, 0, 1.4), B('bell', 160, 1.4, 0, -1.5), B('bell', 800, 1.1, .8, 1.0), HC(6000, 2), LCs(90, 2)])
R(c, 'Shaker & Percussion', 'perc', 84, 16, hats(700, (4500, -1.0), (10000, 2.0)))
R(c, 'Keys & Piano', 'piano', 58, 60, keys(100, (300, -1.5), (1000, .8), (3000, .8, 1.0), (10000, 1.0)))
R(c, 'Vocal', 'vocals', 60, 55, vocal(100, (260, -1.2), (3000, 1.0, 1.4), (7000, 3.5), (11000, 1.4)))
R(c, 'Percussion Bus', 'perc', 80, 20, perc(280, (950, -1.0), (5000, 1.8), (10000, 1.4)))
# ---- Hip-Hop & Trap
c = 'Hip-Hop & Trap'
R(c, 'Kick', 'drums', 80, 22, kick(28, (58, 1.8), (330, -2.5), (3000, 2.0), .8))
R(c, 'Snare & Clap', 'drums', 80, 22, snare(160, (200, 1.0), (700, -1.5), (3600, 2.5), 1.5))
R(c, 'Hi-Hats', 'perc', 86, 14, hats(600, (4000, -2.0), (10000, 2.0)))
R(c, 'Rap Vocal - Lead', 'vocals', 62, 48, vocal(90, (250, -2.0), (3000, 1.2, 1.8), (6800, 5.0), (12000, 1.8)))
R(c, 'Rap Vocal - Double & Ad-libs', 'vocals', 64, 44, vocal(140, (320, -2.0), (4000, 1.5, 1.5), (7000, 4.0), (13000, 2.0)))
R(c, 'Sample & Keys', 'piano', 58, 60, keys(120, (300, -2.0), (1000, 1.0), (3000, .5, .8), (9000, .6)))
R(c, 'Drum Bus', 'drums', 72, 28, drumbus(30, (60, 1.6), (320, -1.5), (3500, 1.8), 1.2, True))
# ---- R&B & Soul
c = 'R&B & Soul'
R(c, 'Lead Vocal', 'vocals', 56, 60, vocal(85, (240, -1.2), (2800, .6, 1.5), (6500, 3.5), (11000, 1.8)))
R(c, 'Backing Vocals', 'vocals', 50, 65, vocal(160, (320, -2.0), (3500, .5, 1.2), (7000, 3.0), (12000, 2.0)))
R(c, 'Rhodes & Keys', 'piano', 55, 65, keys(90, (300, -1.5), (800, .8), (3000, .5, 1.0), (9000, .8)))
R(c, 'Electric Bass', 'bass', 64, 50, bassinst(30, (70, 1.2), (220, -1.2), (800, .8, 1.2), 7000))
R(c, 'Soul Drums', 'drums', 62, 38, drumbus(35, (70, 1.2), (350, -1.2), (3000, 1.2), .8))
R(c, 'Synth Bass', 'bass', 62, 55, bassinst(28, (55, 1.4), (200, -1.5), (700, .6, 1.0), 6000))
R(c, 'Strings & Pads', 'pad', 48, 90, pad(120, (300, -1.5), (1400, .8), (9000, 1.2), (4000, 1.0)))
# ---- Pop
c = 'Pop'
R(c, 'Lead Vocal', 'vocals', 60, 50, vocal(85, (260, -1.5), (3500, 1.2, 1.6), (7000, 4.5), (12500, 2.0)))
R(c, 'Backing Vocals', 'vocals', 52, 58, vocal(150, (320, -2.0), (3800, .8, 1.2), (7200, 3.5), (13000, 2.0)))
R(c, 'Drum Kit', 'drums', 68, 30, drumbus(32, (65, 1.5), (330, -1.5), (3600, 1.8), 1.4, True))
R(c, 'Bass', 'bass', 66, 42, bassinst(30, (62, 1.3), (200, -1.5), (900, 1.0, 1.0), 7000))
R(c, 'Synth & Keys', 'lead', 64, 45, lead(130, (330, -1.5), (3000, 1.0, 1.2), (11000, 1.0, 1.2)))
R(c, 'Acoustic Guitar', 'acoustic', 58, 52, acoustic(95, (110, -1.5), (260, -1.5), (3200, 1.5, 1.2), (11000, 1.0)))
R(c, 'Piano', 'piano', 54, 60, keys(80, (280, -1.5), (900, .8), (3200, .8, 1.0), (10000, 1.0)))
# ---- Reggaeton & Latin
c = 'Reggaeton & Latin'
R(c, 'Dembow Drums', 'drums', 78, 24, drumbus(32, (58, 1.8), (300, -1.5), (3200, 2.0), 1.2, True))
R(c, 'Kick', 'drums', 78, 22, kick(28, (52, 2.0), (310, -2.5), (3000, 2.2), .8))
R(c, 'Snare & Rim', 'drums', 80, 22, snare(170, (210, 1.0), (720, -1.5), (4000, 2.5), 1.5))
R(c, 'Latin Percussion', 'perc', 78, 20, perc(260, (850, -1.0), (4800, 2.0), (11000, 1.5)))
R(c, 'Vocal', 'vocals', 62, 48, vocal(95, (260, -1.5), (3200, 1.2, 1.6), (6800, 4.5), (12000, 1.8)))
R(c, 'Spanish Guitar', 'acoustic', 56, 50, acoustic(100, (120, -1.5), (280, -1.5), (3400, 1.2, 1.2), (11000, 1.2)))
R(c, 'Synth & Pluck', 'lead', 66, 38, lead(160, (380, -1.5), (3000, 1.5, 1.0), (10000, 1.0, 1.0)))
# ---- Rock & Metal
c = 'Rock & Metal'
R(c, 'Kick', 'drums', 76, 26, kick(35, (80, 1.5), (380, -3.0), (4000, 2.5), 1.0, 1.4))
R(c, 'Snare', 'drums', 76, 26, snare(120, (190, 1.5), (850, -2.0), (3600, 2.0), 1.5))
R(c, 'Toms & Overheads', 'drums', 66, 34, [LC(70, 2), B('bell', 120, 1.1, .5, 1.2), B('bell', 400, 1.4, 0, -2.0), B('bell', 4500, .9, 1.5, .5), B('hs', 11000, 1.0, 1.5, 1.0)])
R(c, 'Bass Guitar', 'bass', 66, 40, bassinst(35, (90, 1.5), (250, -2.0), (1100, 1.2, 1.2), 5000))
R(c, 'Rhythm Guitar - Crunch', 'dist', 68, 34, dist(85, 9000, (300, -2.0), (800, 1.2), (2800, 1.5, -.5), (6200, -2.0)))
R(c, 'Rhythm Guitar - High Gain', 'dist', 72, 28, dist(95, 8000, (320, -2.5), (700, 1.5), (2500, 1.2, -1.0), (5800, -3.0)))
R(c, 'Lead Guitar', 'dist', 62, 40, dist(110, 9500, (350, -2.0), (900, 1.5), (3200, 1.5, .5), (6500, -2.0)))
R(c, 'Vocal', 'vocals', 62, 48, vocal(100, (280, -1.5), (3500, 1.2, 1.6), (6500, 4.5), (11000, 1.5)))
# ---- Acoustic & Jazz
c = 'Acoustic & Jazz'
R(c, 'Acoustic Guitar - Strummed', 'acoustic', 52, 55, acoustic(90, (110, -1.8), (250, -1.5), (3000, 1.5, 1.2), (11000, 1.0)))
R(c, 'Acoustic Guitar - Fingerstyle', 'acoustic', 46, 62, acoustic(80, (100, -1.2), (240, -1.0), (3200, 1.2, 1.0), (12000, 1.2)))
R(c, 'Upright Bass', 'bass', 48, 62, bassinst(35, (90, 1.2), (250, -1.5), (800, .8, 1.2), 5000))
R(c, 'Piano', 'piano', 46, 68, keys(70, (280, -1.2), (900, .6), (3000, .6, .8), (11000, 1.0)))
R(c, 'Vocal - Natural', 'vocals', 50, 60, vocal(80, (240, -1.2), (3000, .6, 1.2), (6500, 3.0), (12000, 1.5)))
R(c, 'Drum Kit - Brushes & Room', 'drums', 52, 50, drumbus(40, (90, .8), (350, -1.2), (3500, .8), 1.5))
R(c, 'Horns & Sax', 'horn', 56, 55, orch(120, (320, -1.5), (1100, .8), (3200, .6, .8), (10000, 1.0)))
# ---- Lo-fi & Chill
c = 'Lo-fi & Chill'
R(c, 'Dusty Drums', 'drums', 58, 55, [LC(45, 2), B('bell', 80, 1.0, 1.0, 1.0), B('bell', 400, 1.2, 0, -1.5), B('bell', 3000, 1.0, .8, 0), B('hs', 7000, 1.0, -1.5, -2.0), HC(11000, 1)])
R(c, 'Rhodes & Keys', 'piano', 50, 70, [LC(90, 2), B('bell', 300, 1.1, 0, -1.5), B('bell', 900, .9, 0, 1.0), B('hs', 6000, 1.0, 0, -1.5), HC(12000, 1)])
R(c, 'Warm Bass', 'bass', 56, 62, bassinst(32, (65, 1.4), (210, -1.2), (700, .5, 1.0), 4500))
R(c, 'Vocal Sample', 'vocals', 54, 60, [LC(150, 2), B('bell', 400, 1.0, 0, -1.5), B('bell', 1600, 1.0, 0, 1.2), HC(9000, 2)])
R(c, 'Jazz Guitar', 'acoustic', 50, 62, acoustic(100, (120, -1.5), (300, -1.2), (2400, .6, 1.2), (8000, .6)))
R(c, 'Vinyl Texture Tame', 'general', 40, 60, [LC(35, 1), B('bell', 4500, .9, 0, -1.2), B('hs', 9000, 1.0, 0, -1.5)])
# ---- Synthwave
c = 'Synthwave'
R(c, 'Gated Snare', 'drums', 80, 24, snare(150, (200, 1.5), (800, -1.5), (3500, 2.5), 2.0))
R(c, 'Drums', 'drums', 72, 28, drumbus(32, (60, 1.5), (320, -1.5), (3500, 1.8), 1.5, True))
R(c, 'Arp Bass', 'bass', 66, 40, bassinst(30, (58, 1.4), (200, -1.5), (1000, 1.0, 1.0), 7000))
R(c, 'Lead Synth', 'lead', 70, 40, lead(170, (380, -1.5), (3000, 1.2, 1.2), (11000, 1.0, 1.2)))
R(c, 'Pad', 'pad', 50, 100, pad(120, (300, -2.0), (1400, .8), (9000, 1.6), (4000, 1.5)))
R(c, 'Retro Vocal', 'vocals', 56, 55, vocal(120, (280, -1.5), (3000, .8, 1.5), (6500, 3.5), (12000, 1.8)))
# ---- Cinematic
c = 'Cinematic'
R(c, 'Strings Section', 'strings', 40, 85, orch(80, (300, -1.5), (1000, .8), (3000, 0, 1.0), (11000, 1.2)))
R(c, 'Brass Section', 'hornsec', 48, 60, orch(100, (320, -1.5), (1200, .8), (3200, .8, 1.0), (10000, .8)))
R(c, 'Woodwinds', 'wood', 42, 70, orch(110, (350, -1.2), (1300, .8), (3500, 0, 1.0), (11000, 1.0)))
R(c, 'Piano - Intimate', 'piano', 40, 75, keys(70, (260, -1.2), (800, .6), (3000, .4, .8), (11000, 1.0)))
R(c, 'Epic Percussion', 'perc', 62, 45, [LC(35, 2), B('bell', 70, 1.0, 1.0, 1.5), B('bell', 300, 1.2, 0, -2.0), B('bell', 3500, 1.0, 2.0, 0), B('hs', 9000, 1.0, 1.2, .5)])
R(c, 'Choir', 'vocals', 36, 90, vocal(120, (300, -1.5), (3000, 0, 1.2), (7000, 2.5), (12000, 1.5)))
R(c, 'Sub Boom & Braam', 'bass', 52, 90, [LC(22, 4), B('bell', 42, .9, 0, 1.2), B('bell', 180, 1.2, 0, -1.5), B('bell', 1500, 1.0, .8, 0), HC(6000, 2)])
# ---- Romanian Music
c = 'Romanian Music'
R(c, 'Voce Pop', 'vocals', 60, 50, vocal(90, (260, -1.5), (3200, 1.0, 1.6), (6800, 4.0), (12000, 1.6)))
R(c, 'Voce Populară', 'vocals', 54, 56, vocal(95, (280, -1.5), (2800, .8, 1.8), (6500, 3.5), (10000, 1.2)))
R(c, 'Acordeon', 'piano', 52, 55, [LC(110, 2), B('bell', 280, 1.1, 0, -1.5), B('bell', 1200, .9, .5, 1.2), B('bell', 3500, 1.2, .5, -.8), HC(11000, 1)])
R(c, 'Vioară & Țambal', 'strings', 48, 60, [LC(160, 2), B('bell', 350, 1.1, 0, -1.5), B('bell', 2500, .9, 1.0, 1.0), B('hs', 9000, 1.0, 1.0, .8)])
R(c, 'Clarinet & Saxofon', 'horn', 54, 55, orch(120, (330, -1.5), (1100, .8), (3000, .6, 1.0), (9000, .8)))
R(c, 'Bas', 'bass', 64, 46, bassinst(32, (80, 1.3), (220, -1.5), (850, .8, 1.2), 6000))
R(c, 'Tobe & Percuție', 'drums', 68, 30, drumbus(34, (75, 1.4), (330, -1.5), (3200, 1.6), 1.2, True))
R(c, 'Sintetizator (Keyboard)', 'lead', 62, 46, lead(140, (350, -1.5), (2800, .8, 1.2), (10000, 1.0, 1.0)))

# ============================================================================ 808
c = '808'
S8 = lambda item, sep, dec, bands: add(c, item, 'bass', sep, dec, bands, 's808')
S8('Sub Clean', 70, 55, [LC(22, 3), B('bell', 58, 1.0, 0, .8), B('bell', 210, 1.5, 0, -1.5), B('bell', 2500, 1.0, 1.2, 0), HC(9000, 2)])
S8('Trap Hard', 78, 40, [LC(25, 3), B('bell', 50, 1.0, 0, 1.5), B('bell', 180, 1.2, 0, -2.0), B('bell', 2800, 1.0, 2.5, 0), B('bell', 4500, 1.5, 1.0, 0)])
S8('Translation (Small Speakers)', 66, 55, [LC(28, 3), B('bell', 60, 1.0, 0, .6), B('bell', 140, 1.0, 0, 1.8), B('bell', 280, 1.2, 0, 1.5), B('bell', 2000, 1.0, 1.0, 0)])
S8('Mono Sub', 68, 55, [LC(24, 3), LCs(120, 3), B('bell', 55, 1.0, 0, 1.0, st='M'), B('bell', 2500, 1.0, 1.0, 0), HC(10000, 2)])
S8('Kick Pocket (external sidechain)', 70, 50, [LC(24, 3), B('bell', 55, 1.1, 0, 0, dyn=D(-30, 4.0, 5.0, streams=2, sc=(2, 1))), B('bell', 220, 1.4, 0, -1.5), B('bell', 2500, 1.0, 1.0, 0)])
S8('Tight Tail', 72, 45, [LC(24, 3), B('bell', 52, .9, 0, 0, dyn=D(-28, 3.0, 6.0, streams=2, expand=True)), B('bell', 220, 1.4, 0, -1.2), B('bell', 2500, 1.0, .8, 0)])
S8('Long Glide', 62, 90, [LC(22, 3), B('bell', 38, .9, 0, 1.2), B('bell', 56, 1.2, 0, .8), B('bell', 230, 1.3, 0, -2.0), B('bell', 800, 1.0, 0, .6)])
S8('Distorted & Saturated', 70, 50, [LC(30, 3), B('bell', 70, 1.0, 0, .8), B('bell', 350, 1.0, 0, -1.5), B('bell', 1200, 1.0, 0, 1.0), B('bell', 6000, 1.5, 0, -2.5, dyn=D(-26, 3.0, 3.0, streams=2)), HC(14000, 1)])
S8('Reggaeton Boom', 72, 50, [LC(24, 3), B('bell', 48, 1.0, 0, 1.8), B('bell', 160, 1.2, 0, -1.0), B('bell', 2000, 1.0, 1.5, 0)])
S8('Lo-fi Warm', 60, 70, [LC(30, 3), B('bell', 65, 1.0, 0, .8), B('bell', 250, 1.2, 0, -1.0), B('hs', 6000, 1.0, 0, -2.0), HC(9000, 1)])

# ============================================================================ FIX (quick corrections on any source)
c = 'Fix'
FX = lambda item, bands, sep=50, dec=45, src='general': add(c, item, src, sep, dec, bands, 'fix')
FX('Too Bright', [B('bell', 3500, .8, 0, -1.5), B('hs', 9000, 1.0, -1.0, -1.5), B('bell', 5000, 1.4, 0, 0, dyn=D(-28, 2.5, 3.0, streams=2))])
FX('Muddy', [B('bell', 250, 1.0, 0, -2.0), B('bell', 400, 1.2, 0, -1.0, dyn=D(-26, 2.5, 2.5, streams=2))])
FX('Thin & Weak Low-Mids', [B('ls', 150, 1.0, 0, 1.5), B('bell', 300, 1.0, 0, 1.0)])
FX('Harsh Upper Mids', [B('bell', 2800, 1.2, 0, -2.0, dyn=D(-28, 3.0, 3.0, streams=2)), B('bell', 4000, 1.4, -.8, -1.0)])
FX('Boxy', [B('bell', 450, 1.5, 0, -2.0), B('bell', 650, 1.5, 0, -1.0)])
FX('Honky Mids', [B('bell', 1000, 1.5, 0, -2.0), B('bell', 700, 1.2, 0, -1.0)])
FX('Sub Cleanup', [LC(30, 4), B('bell', 100, 1.0, 0, -.8)])
FX('Mono Bass (Side Low Cut)', [LCs(140, 3)])
FX('De-Ess (Broad)', [B('bell', 7000, 1.4, 0, 0, dyn=D(-30, 4.0, 4.0, streams=3)), B('hs', 11000, 1.0, -.5, 0)])
FX('Dull - Add Air', [B('hs', 10000, 1.0, 1.5, 2.0), B('bell', 3000, 1.0, 1.0, 0)])
FX('Harsh Cymbals & Hats', [B('bell', 6000, 1.5, 0, -2.0, dyn=D(-28, 3.0, 3.0, streams=2)), B('hs', 10000, 1.0, 0, -1.0)], 70, 25, 'perc')
FX('Proximity & Plosives', [LC(80, 2), B('bell', 200, 1.1, 0, -2.0)], 60, 50, 'vocals')

# ============================================================================ SPOKEN VOICE
c = 'Spoken Voice'
VO = lambda item, sep, dec, bands: add(c, item, 'vocals', sep, dec, bands, 'voice')
VO('Podcast - Male Voice', 55, 55, [LC(80, 3), B('bell', 180, 1.0, 0, -1.5), B('bell', 3200, 1.0, .8, 1.5), B('bell', 6500, 2.5, 0, 0, dyn=D(-28, 4.0, 4.0, streams=3)), B('hs', 11000, 1.0, 0, 1.0)])
VO('Podcast - Female Voice', 55, 55, [LC(100, 3), B('bell', 250, 1.0, 0, -1.5), B('bell', 3500, 1.0, .8, 1.5), B('bell', 7500, 2.5, 0, 0, dyn=D(-28, 4.0, 4.0, streams=3)), B('hs', 12000, 1.0, 0, 1.0)])
VO('Broadcast Polish', 58, 50, [LC(90, 3), B('bell', 200, 1.0, 0, -2.0), B('bell', 2500, 1.0, 1.0, 1.5), B('bell', 5000, 1.0, .8, .5), B('bell', 7000, 2.5, 0, 0, dyn=D(-28, 4.0, 4.0, streams=3)), B('hs', 11000, 1.0, 0, 1.2)])
VO('Interview & Phone Clean-up', 52, 55, [LC(120, 3), B('bell', 300, 1.0, 0, -2.0), B('bell', 1800, 1.0, 0, 1.0), B('bell', 4000, 1.2, 0, -1.0), HC(9000, 2)])
VO('Voice-over - Warm Documentary', 50, 65, [LC(75, 3), B('bell', 120, 1.0, 0, 1.0), B('bell', 280, 1.1, 0, -1.5), B('bell', 3000, 1.0, .4, 1.0), B('bell', 6500, 2.5, 0, 0, dyn=D(-28, 4.0, 3.5, streams=3))])
VO('Dialogue & Video Clarity', 60, 48, [LC(100, 3), B('bell', 250, 1.0, 0, -1.5), B('bell', 3000, 1.0, 1.2, 1.5), B('bell', 5500, 1.2, .8, 0), B('hs', 10000, 1.0, 0, .8)])


# ============================================================================ WIDENING (V2.2.1)
# MONO sources: a mono signal has no Side, so Width does nothing. Each band here is a frequency region in PanWidth mode with a Pan: neighbouring regions go to opposite sides
# ("spectral panning"), which makes a stereo image from a mono source with no delay (no comb filtering). Pan law: constant power, so the mono sum of a region panned by p is
#   (sqrt(1 + sin^2(p*90deg)) + cos(p*90deg)) / 2   -> 25 %: -0.04 dB, 45 %: -0.2 dB, 70 %: -0.9 dB (checked in validate()). Everything below ~150 Hz stays in the centre.
# STEREO sources: Width on regions (Mid goes down, Side up), bass stays mono (low cut on the Side); where it fits, the Tonal stream is widened more than the Transient (punch stays centred).
import math as _m
def mono_sum_db(pan_pct):
    a = abs(pan_pct) / 100.0 * _m.pi / 2
    return 20 * _m.log10((_m.sqrt(1 + _m.sin(a) ** 2) + _m.cos(a)) / 2)
AMT = dict(Subtle=25, Medium=45, Wide=70)
def pick(centers, tapers, n):
    n = min(n, len(centers)); idx = sorted(set(round(i * (len(centers) - 1) / max(1, n - 1)) for i in range(n))) if n > 1 else [0]
    return [(centers[i], tapers[i]) for i in idx]
def spectral_pan(centers, tapers, level, n, q=1.6, progressive=False):
    sel = pick(centers, tapers, n); bands = []
    for k, (f, t) in enumerate(sel):
        sign = (-1 if k % 2 == 0 else 1)
        if progressive: sign = -1 + 2.0 * k / max(1, len(sel) - 1)       # low register left ... high register right
        bands.append(B('bell', f, q, 0, 0, st='PW', w=100, pan=round(sign * AMT[level] * t, 1)))
    return bands
NB = dict(Subtle=4, Medium=6, Wide=8)
MONO = [   # item, source, sep, dec, centres, tapers, progressive
    ('Rhythm Guitar',        'dist',     45, 40, [180, 360, 720, 1400, 2800, 5000, 8000, 12000], [.6, .8, 1, 1, 1, 1, .9, .8], False),
    ('Acoustic Guitar',      'acoustic', 40, 55, [200, 400, 800, 1600, 3200, 5600, 9000, 13000], [.5, .7, .9, 1, 1, 1, .9, .8], False),
    ('Synth Lead & Pluck',   'lead',     50, 45, [250, 500, 1000, 2000, 4000, 7000, 11000, 15000], [.5, .6, .8, 1, 1, 1, 1, .9], False),
    ('Pad',                  'pad',      35, 80, [150, 300, 600, 1200, 2400, 4800, 9000, 14000], [.8, 1, 1, 1, 1, 1, 1, .9], False),
    ('Keys & Piano',         'piano',    40, 60, [220, 440, 880, 1760, 3500, 7000], [.8, .9, 1, 1, 1, .9], True),
    ('Strings & Brass',      'strings',  35, 70, [250, 500, 1000, 2000, 4000, 8000], [.6, .8, 1, 1, .9, .8], False),
    ('Hi-Hats & Percussion', 'perc',     60, 25, [2500, 4000, 6500, 10000, 14000], [.7, .9, 1, 1, .9], False),
    ('Backing Vocals',       'vocals',   55, 50, [300, 600, 1200, 2400, 4800, 9000], [.5, .7, .9, 1, 1, .9], False),
]
for item, src, sp, dc, cen, tap, prog in MONO:
    for lv in ('Subtle', 'Medium', 'Wide'):
        add('Widening', f'Mono - {item} - {lv}', src, sp, dc, spectral_pan(cen, tap, lv, NB[lv], progressive=prog), 'wide')
for lv in ('Subtle', 'Medium'):
    add('Widening', f'Mono - Lead Vocal Air - {lv}', 'vocals', 55, 50, spectral_pan([6000, 9000, 13000], [.6, .9, 1.0], lv, 3), 'wide')

def width_bands(lcs, centers, w, tw=None, q=.8, tw_tr=100):
    b = [LCs(lcs, 2)]
    for f in centers:
        b.append(B('bell', f, q, 0, 0, st='PW', w=(tw_tr if tw else w), pan=0, tst=(('PW', 0, tw) if tw else None)))
    return b
STEREO = [   # item, source, sep, dec, Side low cut, centres, (Subtle width, Wide width), tonal-wider (Subtle, Wide) or None, transient width
    ('Pad & Synth',      'pad',      35, 80, 140, [450, 1800, 6000, 12000], (120, 155), (135, 170), 105),
    ('Drum Bus',         'drums',    55, 40, 120, [250, 1200, 5000, 11000], (100, 100), (135, 170), 100),
    ('Guitars',          'dist',     45, 40, 100, [400, 1500, 5000, 10000], (115, 130), (130, 165), 110),
    ('Keys',             'piano',    40, 60, 120, [500, 2000, 7000],        (115, 140), None, 100),
    ('Strings & Brass',  'strings',  35, 70, 120, [400, 1500, 5000, 10000], (115, 140), None, 100),
    ('Percussion Bus',   'perc',     60, 25, 200, [3000, 7000, 12000],      (125, 160), None, 100),
]
for item, src, sp, dc, lcs, cen, ws, tws, trw in STEREO:
    for k, lv in enumerate(('Subtle', 'Wide')):
        if tws:
            bands = width_bands(lcs, cen, ws[k], tw=tws[k], tw_tr=(trw if lv == 'Subtle' else trw + (10 if trw > 100 else 0)))
        else:
            bands = width_bands(lcs, cen, ws[k])
        add('Widening', f'Stereo - {item} - {lv}', src, sp, dc, bands, 'wide')
add('Widening', 'Stereo - Mix Bus - Subtle', 'general', 50, 42, [LCs(120, 2), B('bell', 1500, .7, 0, 0, st='PW', w=104), B('bell', 6000, .6, 0, 0, st='PW', w=112), B('bell', 12000, .6, 0, 0, st='PW', w=116)], 'wide')
add('Widening', 'Stereo - Mix Bus - Wide', 'general', 50, 42, [LCs(120, 2), B('bell', 800, .7, 0, 0, st='PW', w=106), B('bell', 3000, .6, 0, 0, st='PW', w=122), B('bell', 8000, .6, 0, 0, st='PW', w=135), B('bell', 14000, .6, 0, 0, st='PW', w=140)], 'wide')
add('Widening', 'Stereo - Master - Subtle', 'general', 45, 45, [LCs(120, 2), B('bell', 5000, .6, 0, 0, st='PW', w=108), B('bell', 12000, .6, 0, 0, st='PW', w=112)], 'wide')
add('Widening', 'Stereo - Master - Wide', 'general', 45, 45, [LCs(120, 2), B('bell', 2500, .6, 0, 0, st='PW', w=108), B('bell', 6500, .6, 0, 0, st='PW', w=120), B('bell', 13000, .6, 0, 0, st='PW', w=125)], 'wide')

# ============================================================================ VALIDATION
def curve_peak(p):
    """rough combined response: mean of the two streams' bell/shelf/cut gains, summed in log-frequency; returns the max boost in dB"""
    import numpy as np
    fx = np.geomspace(20, 20000, 400); tot = np.zeros_like(fx); totT = np.zeros_like(fx); totN = np.zeros_like(fx)
    for b in p['bands']:
        k = b['kind']
        if k in ('lc', 'hc'): continue
        for arr, g in ((totT, b['tg']), (totN, b['ng'])):
            if k == 'bell': arr += g * np.exp(-(np.log2(fx / b['f']) ** 2) / (2 * (0.9 / max(b['q'], .3)) ** 2))
            elif k == 'hs': arr += g / (1 + np.exp(-(np.log2(fx / b['f'])) * 3))
            elif k == 'ls': arr += g / (1 + np.exp((np.log2(fx / b['f'])) * 3))
    return float(((totT + totN) / 2).max()), float(((totT + totN) / 2).min())

def validate():
    errs = []; names = set()
    lim = dict(master=(1.8, 1.8), mix=(3.2, 3.2), role=(6.0, 3.5), s808=(6.0, 3.0), fix=(2.5, 2.5), voice=(3.0, 3.0), wide=(0.01, 0.01))
    for p in PRESETS:
        full = f"{p['cat']} - {p['item']}"
        if full in names: errs.append('duplicate name ' + full)
        names.add(full)
        if not 1 <= len(p['bands']) <= 8: errs.append(f'{full}: {len(p["bands"])} bands')
        if not (10 <= p['sep'] <= 95 and 5 <= p['dec'] <= 250): errs.append(f'{full}: sep/dec out of range')
        gmax, pk = lim[p['kind']]
        for b in p['bands']:
            if not 10 <= b['f'] <= 20000: errs.append(f'{full}: freq {b["f"]}')
            if not .3 <= b['q'] <= 12: errs.append(f'{full}: Q {b["q"]}')
            if max(abs(b['tg']), abs(b['ng'])) > gmax + 1e-6: errs.append(f'{full}: gain {b["tg"]}/{b["ng"]} at {b["f"]} exceeds {gmax}')
            if b['dyn'] and b['dyn']['rng'] > (3.0 if p['kind'] == 'master' else 6.0): errs.append(f'{full}: dynamic range {b["dyn"]["rng"]}')
        fr = sorted(b['f'] for b in p['bands'] if b['kind'] in ('bell', 'notch') and b['st'] == 'S')
        for a, b2 in zip(fr, fr[1:]):
            if b2 / a < 1.05: errs.append(f'{full}: two bells within 5 % ({a}, {b2})')
        hi, lo = curve_peak(p)
        if hi > pk or lo < -pk - 2.5: errs.append(f'{full}: combined curve {lo:.1f}..{hi:.1f} dB')
        if p['kind'] == 'wide':
            for b in p['bands']:
                if b['st'] == 'PW':
                    if abs(b['pan']) > 70.01: errs.append(f'{full}: pan {b["pan"]} at {b["f"]} above 70 %')
                    if 'Mono' in full and mono_sum_db(b['pan']) < -1.0: errs.append(f'{full}: mono sum {mono_sum_db(b["pan"]):.2f} dB at {b["f"]}')
                    if not 40 <= b['w'] <= 180 or (b['tst'] and not 40 <= b['tst'][2] <= 200): errs.append(f'{full}: width out of range')
                    if 'Mono' in full and b['f'] < 150: errs.append(f'{full}: a panned region below 150 Hz')
            if 'Mono' in full:
                pans = [b['pan'] for b in p['bands']]
                if not all(pans[i] * pans[i + 1] < 0 for i in range(len(pans) - 1)) and 'Keys' not in full: errs.append(f'{full}: neighbouring regions are not on opposite sides')
        if p['kind'] in ('master', 'mix') and p['bands'][0]['kind'] != 'lc': errs.append(f'{full}: no low cut first')
    return errs

# ============================================================================ EMIT C++
KIND = dict(bell='FilterType::Bell', ls='FilterType::LowShelf', hs='FilterType::HighShelf', lc='FilterType::LowCut', hc='FilterType::HighCut', nt='FilterType::Notch')
def cpp_band(b):
    d = b['dyn']
    dyn = '0, false, 0, 0, 0, 1, 1' if not d else f"{d['streams']}, {'true' if d['expand'] else 'false'}, {d['thr']:g}, {d['ratio']:g}, {d['rng']:g}, {d['sc'][0]}, {d['sc'][1]}"
    tail = ''
    if b['pan'] or b['tst']:   # V2.2.1: Pan, and a separate stereo setting for the Tonal stream
        t = b['tst']; tail = f", {b['pan']:g}, {'true' if t else 'false'}, StereoMode::{ST[t[0]] if t else 'Stereo'}, {t[1] if t else 0:g}, {t[2] if t else 100:g}"
    return f"{{ {KIND[b['kind']]}, {b['f']:g}, {b['q']:g}, {b['tg']:g}, {b['ng']:g}, StereoMode::{ST[b['st']]}, {b['w']:g}, {b['slope']}, {dyn}{tail} }}"
def emit(path, only=None, skip=None):
    lines = []
    for p in PRESETS:
        if (only and p['cat'] not in only) or (skip and p['cat'] in skip): continue
        nm = (f"{p['cat']} - {p['item']}").replace('"', '\\"')
        bs = ',\n            '.join(cpp_band(b) for b in p['bands'])
        lines.append(f'        {{ "{nm}", "{p["cat"]}", {p["src"]}, {p["sep"]:.1f}f, {p["dec"]:.1f}f, {p["sens"]:.1f}f, {{\n            {bs} }} }},')
    open(path, 'w', encoding='utf-8').write('\n'.join(lines) + '\n')

if __name__ == '__main__':
    errs = validate()
    cats = OrderedDict()
    for p in PRESETS: cats[p['cat']] = cats.get(p['cat'], 0) + 1
    print(len(PRESETS), 'presets;', len(cats), 'categories')
    for k, v in cats.items(): print(f'  {k}: {v}')
    if errs:
        print('\n'.join(errs)); sys.exit(1)
    if len(sys.argv) > 1: emit(sys.argv[1], skip=('Widening',)); print('emitted', sys.argv[1])
    if len(sys.argv) > 2: emit(sys.argv[2], only=('Widening',)); print('emitted', sys.argv[2])
