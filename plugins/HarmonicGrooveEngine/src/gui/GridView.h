#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "../core/Grid.h"
#include "../core/Zone.h"
#include "../harmony/ModulationZones.h"

namespace hge {

/**
 * Visual representation of the cellular automata grid
 * Shows cells, zones, and modulation areas
 */
class GridView : public juce::Component, public juce::Timer {
public:
    GridView(Grid& grid) : grid(grid) {
        startTimerHz(30);  // 30fps refresh
    }

    ~GridView() override {
        stopTimer();
    }

    void paint(juce::Graphics& g) override {
        auto bounds = getLocalBounds().toFloat();
        float cellSize = std::min(bounds.getWidth(), bounds.getHeight()) / GRID_SIZE;

        // Background
        g.fillAll(juce::Colour(0xff1a1a2e));

        // Draw zone backgrounds
        drawZones(g, cellSize);

        // Draw modulation zones (corners)
        drawModulationZones(g, cellSize);

        // Draw cells
        drawCells(g, cellSize);

        // Draw grid lines
        if (showGridLines) {
            drawGridLines(g, cellSize);
        }
    }

    void mouseDown(const juce::MouseEvent& e) override {
        toggleCellAt(e.position);
    }

    void mouseDrag(const juce::MouseEvent& e) override {
        toggleCellAt(e.position);
    }

    void timerCallback() override {
        repaint();
    }

    void setShowGridLines(bool show) { showGridLines = show; }
    void setShowZones(bool show) { showZones = show; }

private:
    void drawZones(juce::Graphics& g, float cellSize) {
        if (!showZones) return;

        // Bassement zone (rows 0-7) - blue tint
        g.setColour(juce::Colour(0x15304060));
        g.fillRect(0.0f, 0.0f, GRID_SIZE * cellSize, 8 * cellSize);

        // Pad zone (rows 8-23) - green tint
        g.setColour(juce::Colour(0x15306030));
        g.fillRect(0.0f, 8 * cellSize, GRID_SIZE * cellSize, 16 * cellSize);

        // Sparkle zone (rows 24-31) - purple tint
        g.setColour(juce::Colour(0x15603060));
        g.fillRect(0.0f, 24 * cellSize, GRID_SIZE * cellSize, 8 * cellSize);
    }

    void drawModulationZones(juce::Graphics& g, float cellSize) {
        if (!showZones) return;

        constexpr int corner = GRID_SIZE / 4;

        // Bright corner (top-left) - cyan
        g.setColour(juce::Colour(0x2000ffff));
        g.fillRect(0.0f, 0.0f, corner * cellSize, corner * cellSize);

        // Dark corner (top-right) - magenta
        g.setColour(juce::Colour(0x20ff00ff));
        g.fillRect((GRID_SIZE - corner) * cellSize, 0.0f, corner * cellSize, corner * cellSize);

        // Dominant center - yellow
        int center = GRID_SIZE / 2;
        int halfCorner = corner / 2;
        g.setColour(juce::Colour(0x20ffff00));
        g.fillRect((center - halfCorner) * cellSize, (center - halfCorner) * cellSize,
                   corner * cellSize, corner * cellSize);

        // Subdominant (bottom-left) - orange
        g.setColour(juce::Colour(0x20ff8800));
        g.fillRect(0.0f, (GRID_SIZE - corner) * cellSize, corner * cellSize, corner * cellSize);

        // Relative (bottom-right) - lime
        g.setColour(juce::Colour(0x2088ff00));
        g.fillRect((GRID_SIZE - corner) * cellSize, (GRID_SIZE - corner) * cellSize,
                   corner * cellSize, corner * cellSize);
    }

    void drawCells(juce::Graphics& g, float cellSize) {
        for (int y = 0; y < GRID_SIZE; y++) {
            for (int x = 0; x < GRID_SIZE; x++) {
                if (!grid.getCell(x, y)) continue;

                int age = grid.getCellAge(x, y);
                juce::Colour cellColor = getCellColor(y, age);

                float padding = cellSize * 0.1f;
                g.setColour(cellColor);
                g.fillRoundedRectangle(
                    x * cellSize + padding,
                    y * cellSize + padding,
                    cellSize - 2 * padding,
                    cellSize - 2 * padding,
                    cellSize * 0.2f
                );
            }
        }
    }

    juce::Colour getCellColor(int row, int age) {
        // Base color by zone
        juce::Colour base;
        if (row < 8) {
            base = juce::Colour(0xff4a90d9);  // Blue for bass
        } else if (row < 24) {
            base = juce::Colour(0xff50c878);  // Green for pad
        } else {
            base = juce::Colour(0xffda70d6);  // Purple for sparkle
        }

        // Brighten based on age
        float brightness = std::min(1.0f, 0.6f + age * 0.04f);
        return base.withMultipliedBrightness(brightness);
    }

    void drawGridLines(juce::Graphics& g, float cellSize) {
        g.setColour(juce::Colour(0x20ffffff));

        for (int i = 0; i <= GRID_SIZE; i++) {
            // Vertical lines
            g.drawLine(i * cellSize, 0, i * cellSize, GRID_SIZE * cellSize, 0.5f);
            // Horizontal lines
            g.drawLine(0, i * cellSize, GRID_SIZE * cellSize, i * cellSize, 0.5f);
        }

        // Zone dividers (thicker)
        g.setColour(juce::Colour(0x40ffffff));
        g.drawLine(0, 8 * cellSize, GRID_SIZE * cellSize, 8 * cellSize, 1.0f);
        g.drawLine(0, 24 * cellSize, GRID_SIZE * cellSize, 24 * cellSize, 1.0f);
    }

    void toggleCellAt(juce::Point<float> pos) {
        float cellSize = std::min(getWidth(), getHeight()) / static_cast<float>(GRID_SIZE);
        int x = static_cast<int>(pos.x / cellSize);
        int y = static_cast<int>(pos.y / cellSize);

        if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE) {
            int key = y * GRID_SIZE + x;
            if (lastToggledCell != key) {
                grid.toggleCell(x, y);
                lastToggledCell = key;
                repaint();
            }
        }
    }

    Grid& grid;
    bool showGridLines = true;
    bool showZones = true;
    int lastToggledCell = -1;
};

} // namespace hge
