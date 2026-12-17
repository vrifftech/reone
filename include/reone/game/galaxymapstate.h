/*
 * Copyright (c) 2020-2023 The reone project contributors
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#pragma once

#include <array>

namespace reone {

namespace resource {
class Gff;
}

namespace game {

/**
 * Runtime galaxy map planet state, as the galaxy map script routines and the
 * galaxy map GUI see it.
 *
 * Both titles carry sixteen planets, numbered 0 to 15, whatever planetary.2da
 * defines; any other number is never available or selectable. Each planet
 * keeps the availability and selectability last set, as the value given; any
 * but 0 counts as set.
 *
 * Availability and selectability are independent: a planet can be shown on the
 * map while remaining an invalid travel destination. Selection follows
 * availability alone.
 */
class GalaxyMapState {
public:
    /** The planets the map carries. */
    static constexpr int kPlanetCount = 16;

    /** Number of legacy planet mask bits per half of PARTYTABLE's GlxyMapPlntMsk. */
    static constexpr int kPlanetMaskBits = 16;

    /** Drop all planet state. */
    void reset();

    int rowCount() const { return kPlanetCount; }
    bool isValidRow(int row) const { return row >= 0 && row < kPlanetCount; }

    void setAvailable(int row, int value);
    /** The availability last set for the planet; 0 for a number outside the map. */
    int available(int row) const;
    void setSelectable(int row, int value);
    /** The selectability last set for the planet; 0 for a number outside the map. */
    int selectable(int row) const;

    int selectedPlanet() const { return _selected; }

    /**
     * Select a planet on behalf of the player. An unavailable or out of range
     * row leaves the previous selection in place.
     *
     * \returns whether the selection changed hands
     */
    bool trySelectPlanet(int row);

    /** Put back a selection a save carries, without an availability check. */
    void restoreSelectedPlanet(int row) { _selected = isValidRow(row) ? row : -1; }

    /**
     * Apply the GalaxyMap struct of a PARTYTABLE. A save missing the struct or
     * any of its fields leaves planets unavailable, unselectable and nothing
     * selected.
     */
    void loadFromPartyTable(const resource::Gff &ptGff);

private:
    std::array<int, kPlanetCount> _available {};
    std::array<int, kPlanetCount> _selectable {};
    int _selected {-1};
};

} // namespace game

} // namespace reone
