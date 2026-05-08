# Resources Directory

This directory contains all game assets for the Card Matching Game.

## Directory Structure

```
Resources/
├── cards/              # Card image assets (52 cards)
│   ├── README.md       # Card naming conventions and specifications
│   └── .placeholder    # Placeholder indicator
├── configs/            # Level configuration files
│   ├── README.md       # Configuration format documentation
│   └── level_1.json    # Level 1 configuration
├── undo_button.txt     # Undo button image specifications
└── README.md           # This file
```

## Asset Requirements

### 1. Card Images (52 total)

**Location**: `cards/`

**Naming Convention**: `{suit}_{face}.png`

**Required Files**:
- 13 clubs cards: `clubs_ace.png` through `clubs_king.png`
- 13 diamonds cards: `diamonds_ace.png` through `diamonds_king.png`
- 13 hearts cards: `hearts_ace.png` through `hearts_king.png`
- 13 spades cards: `spades_ace.png` through `spades_king.png`

**Specifications**:
- Format: PNG with transparency
- Recommended size: 200x300 pixels
- Color mode: RGBA
- Aspect ratio: 2:3 (width:height)

### 2. UI Button Images

**Required Files**:
- `undo_button_normal.png` - Normal state
- `undo_button_pressed.png` - Pressed state
- `undo_button_disabled.png` - Disabled state

**Specifications**:
- Format: PNG with transparency
- Recommended size: 100x100 pixels
- Color mode: RGBA

### 3. Configuration Files

**Location**: `configs/`

**Required Files**:
- `level_1.json` - Level 1 configuration (✓ Created)
- Additional level files as needed

**Format**: JSON following the schema documented in `configs/README.md`

## Integration with Code

### CardResConfig Class

The `CardResConfig` class in `Classes/configs/models/CardResConfig.cpp` uses these resources:

```cpp
std::string CardResConfig::getCardTexturePath(CardSuitType suit, CardFaceType face) {
    std::string suitStr = getSuitString(suit);
    std::string faceStr = getFaceString(face);
    return "cards/" + suitStr + "_" + faceStr + ".png";
}
```

### LevelConfigLoader Class

The `LevelConfigLoader` class in `Classes/configs/loaders/LevelConfigLoader.cpp` loads level configurations:

```cpp
LevelConfig* LevelConfigLoader::loadLevelConfig(int levelId) {
    std::string filename = "configs/level_" + std::to_string(levelId) + ".json";
    // Parse JSON and return LevelConfig
}
```

## Asset Creation Guidelines

### Card Images

1. **Consistency**: All cards should have consistent styling, borders, and dimensions
2. **Readability**: Suit symbols and face values should be clearly visible
3. **Background**: Use transparent background or consistent card back color
4. **Quality**: Use high-resolution images to avoid pixelation

### Button Images

1. **Visual Feedback**: Pressed state should provide clear visual feedback
2. **Disabled State**: Should be obviously non-interactive (e.g., 50% opacity)
3. **Icon Design**: Use universally recognized undo/back arrow symbol
4. **Contrast**: Ensure good contrast against the game background

## Placeholder Assets

Currently, this directory contains placeholders and documentation. Before running the game, you need to:

1. ✓ Create the directory structure (completed)
2. ✓ Add level configuration files (level_1.json created)
3. ⚠ Add 52 card PNG images following the naming convention
4. ⚠ Add 3 undo button PNG images (normal, pressed, disabled)

## Testing Assets

For development and testing purposes, you can:

1. Use solid color rectangles with text labels as temporary card images
2. Use Cocos2d-x's built-in UI button with text instead of image buttons
3. Generate placeholder images programmatically

## Asset Sources

Recommended sources for card images:

1. **Free Resources**:
   - OpenGameArt.org
   - Kenney.nl (Game Assets)
   - Itch.io (Free Game Assets)

2. **Custom Creation**:
   - Adobe Illustrator / Inkscape (Vector graphics)
   - Photoshop / GIMP (Raster graphics)
   - Figma (UI design)

3. **Asset Packs**:
   - Search for "playing card sprite sheet" or "card game assets"

## License Considerations

Ensure all assets used have appropriate licenses for your project:
- Commercial use allowed (if applicable)
- Attribution requirements met
- Modification rights (if needed)

## Next Steps

1. Acquire or create the 52 card images
2. Acquire or create the undo button images
3. Place all images in their respective directories
4. Test resource loading in the game
5. Adjust image sizes if needed based on visual appearance

## Notes

- All paths are relative to the Cocos2d-x Resources directory
- The game uses a design resolution of 1080x2080
- Card dimensions in level configs should match actual image dimensions
- Animation duration is set to 200ms in level_1.json
