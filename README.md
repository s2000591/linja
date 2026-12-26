# Linja 0.1

Tuuliharppu. Wind siirtää herätettä kahdeksan värähtelymuodon välillä.
Ice muuttaa siirtymää ja lisää pieniä napsahduksia. Wire ja Tower erottavat
johtimen ja pylvään. Grid tuo mukaan kiinteän 50 ja 100 hertsin surinan.
Horizon säätää heijastuksia.

16-ääninen stereo, velocity ja pitch bend ±2 puolisävelaskelta. Kaikki äänet syntyvät synteesillä.
Ympäristön kello käy myös koskettimien ollessa vapaina. Bloom säätää nousua ja jälkisointia.

Säätimet järjestyksessä (liukusäätimet 0–1)

Wire, Wind, Ice, Tower, Bloom, Grid, Horizon

## Kääntäminen

CMake 3.22+, C++20 ja verkkoyhteys JUCE 8.0.6:n hakemiseen.
Windowsissa Visual Studio 2022 ja Desktop development with C++.

    cmake -S . -B build
    cmake --build build --config Release

VST3 ja Standalone löytyvät build/Linja_artefacts/Release-kansiosta.
Ensiversiossa on JUCE-vakioeditori. Standalone tarvitsee MIDI-syötteen.

## Kuuntelutesti

Riippumaton renderöijä soittaa yhtä sointua 33 sekuntia ja jättää 12 sekuntia hännälle.
Valinnaiset argumentit ovat säätimien järjestyksessä.
Esimerkki Bashissa tai Windowsin cmd:ssä valmiilla render-ohjelmalla.

    g++ -O3 -std=c++20 render.cpp -o render
    ./render | ffmpeg -f f32le -ar 48000 -ac 2 -i - -b:a 320k demo.mp3

Testi tarkistaa hiljaisuuden, äänten kierrätyksen, lähtötason ja lyhyen hännän kolmella näytetaajuudella.

    g++ -O3 -std=c++20 test.cpp -o test-engine
    ./test-engine
