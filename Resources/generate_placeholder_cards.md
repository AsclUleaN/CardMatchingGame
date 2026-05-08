# Generate Placeholder Card Images

This document provides instructions for generating placeholder card images for development and testing.

## Option 1: Using ImageMagick (Command Line)

If you have ImageMagick installed, you can generate simple placeholder cards:

```bash
# Install ImageMagick first (if not installed)
# Windows: choco install imagemagick
# Mac: brew install imagemagick
# Linux: sudo apt-get install imagemagick

# Generate placeholder cards with text labels
suits=("clubs" "diamonds" "hearts" "spades")
faces=("ace" "2" "3" "4" "5" "6" "7" "8" "9" "10" "jack" "queen" "king")

for suit in "${suits[@]}"; do
  for face in "${faces[@]}"; do
    convert -size 200x300 xc:white \
      -fill black -stroke black -strokewidth 2 \
      -draw "rectangle 5,5 195,295" \
      -fill black -pointsize 24 -gravity center \
      -annotate +0-20 "$suit" \
      -annotate +0+20 "$face" \
      "cards/${suit}_${face}.png"
  done
done

# Generate undo button placeholders
convert -size 100x100 xc:lightgray \
  -fill black -stroke black -strokewidth 2 \
  -draw "rectangle 5,5 95,95" \
  -fill black -pointsize 16 -gravity center \
  -annotate +0+0 "UNDO" \
  "undo_button_normal.png"

convert -size 100x100 xc:gray \
  -fill white -stroke white -strokewidth 2 \
  -draw "rectangle 5,5 95,95" \
  -fill white -pointsize 16 -gravity center \
  -annotate +0+0 "UNDO" \
  "undo_button_pressed.png"

convert -size 100x100 xc:lightgray \
  -fill gray -stroke gray -strokewidth 2 \
  -draw "rectangle 5,5 95,95" \
  -fill gray -pointsize 16 -gravity center \
  -annotate +0+0 "UNDO" \
  "undo_button_disabled.png"
```

## Option 2: Using Python with PIL/Pillow

```python
from PIL import Image, ImageDraw, ImageFont
import os

# Create cards directory if it doesn't exist
os.makedirs('cards', exist_ok=True)

suits = ['clubs', 'diamonds', 'hearts', 'spades']
faces = ['ace', '2', '3', '4', '5', '6', '7', '8', '9', '10', 'jack', 'queen', 'king']

# Suit symbols
suit_symbols = {
    'clubs': '♣',
    'diamonds': '♦',
    'hearts': '♥',
    'spades': '♠'
}

# Generate card images
for suit in suits:
    for face in faces:
        # Create white card with border
        img = Image.new('RGBA', (200, 300), 'white')
        draw = ImageDraw.Draw(img)
        
        # Draw border
        draw.rectangle([5, 5, 195, 295], outline='black', width=3)
        
        # Draw suit symbol and face value
        try:
            font_large = ImageFont.truetype("arial.ttf", 48)
            font_small = ImageFont.truetype("arial.ttf", 24)
        except:
            font_large = ImageFont.load_default()
            font_small = ImageFont.load_default()
        
        # Center text
        suit_text = suit_symbols.get(suit, suit[0].upper())
        face_text = face.upper() if face in ['ace', 'jack', 'queen', 'king'] else face
        
        # Draw suit symbol
        draw.text((100, 100), suit_text, fill='black', font=font_large, anchor='mm')
        
        # Draw face value
        draw.text((100, 180), face_text, fill='black', font=font_small, anchor='mm')
        
        # Save image
        filename = f'cards/{suit}_{face}.png'
        img.save(filename)
        print(f'Generated: {filename}')

# Generate undo button images
def create_button(filename, bg_color, text_color, text='UNDO'):
    img = Image.new('RGBA', (100, 100), bg_color)
    draw = ImageDraw.Draw(img)
    
    # Draw border
    draw.rectangle([5, 5, 95, 95], outline=text_color, width=2)
    
    # Draw text
    try:
        font = ImageFont.truetype("arial.ttf", 20)
    except:
        font = ImageFont.load_default()
    
    draw.text((50, 50), text, fill=text_color, font=font, anchor='mm')
    img.save(filename)
    print(f'Generated: {filename}')

create_button('undo_button_normal.png', 'lightgray', 'black')
create_button('undo_button_pressed.png', 'gray', 'white')
create_button('undo_button_disabled.png', 'lightgray', 'darkgray')

print('\nAll placeholder images generated successfully!')
```

To run the Python script:

```bash
# Install Pillow if not installed
pip install Pillow

# Run the script
python generate_placeholder_cards.py
```

## Option 3: Using Online Tools

1. **Canva** (https://www.canva.com)
   - Create 200x300px design
   - Add text and shapes
   - Export as PNG
   - Repeat for all 52 cards

2. **Figma** (https://www.figma.com)
   - Create card template
   - Use components for consistency
   - Export all cards at once

3. **Photopea** (https://www.photopea.com)
   - Free online Photoshop alternative
   - Create card template
   - Batch export

## Option 4: Download Free Card Assets

### Recommended Free Resources:

1. **Kenney.nl**
   - URL: https://kenney.nl/assets/boardgame-pack
   - License: CC0 (Public Domain)
   - Includes playing cards

2. **OpenGameArt.org**
   - Search: "playing cards"
   - Various licenses available
   - Check individual asset licenses

3. **Itch.io**
   - Search: "playing cards assets"
   - Many free and paid options
   - Filter by "Free" and "Assets"

## Option 5: Programmatic Generation in Cocos2d-x

You can also generate placeholder cards at runtime in your game code:

```cpp
// In CardView.cpp
Sprite* CardView::createPlaceholderCard(CardSuitType suit, CardFaceType face) {
    // Create a colored rectangle
    auto card = Sprite::create();
    
    // Create a render texture
    auto renderTexture = RenderTexture::create(200, 300);
    renderTexture->beginWithClear(1.0f, 1.0f, 1.0f, 1.0f); // White background
    
    // Draw border
    auto border = DrawNode::create();
    Vec2 rectangle[4] = {
        Vec2(5, 5),
        Vec2(195, 5),
        Vec2(195, 295),
        Vec2(5, 295)
    };
    border->drawPolygon(rectangle, 4, Color4F::TRANSPARENT, 2, Color4F::BLACK);
    border->visit();
    
    // Draw text labels
    auto suitLabel = Label::createWithSystemFont(getSuitString(suit), "Arial", 24);
    suitLabel->setPosition(100, 180);
    suitLabel->setColor(Color3B::BLACK);
    suitLabel->visit();
    
    auto faceLabel = Label::createWithSystemFont(getFaceString(face), "Arial", 32);
    faceLabel->setPosition(100, 120);
    faceLabel->setColor(Color3B::BLACK);
    faceLabel->visit();
    
    renderTexture->end();
    
    return Sprite::createWithTexture(renderTexture->getSprite()->getTexture());
}
```

## Recommended Approach for Development

1. **Phase 1 - Quick Start**: Use Option 5 (programmatic generation) to get started immediately
2. **Phase 2 - Testing**: Use Option 2 (Python script) to generate simple placeholder images
3. **Phase 3 - Production**: Use Option 4 (download professional assets) or hire a designer

## Next Steps

1. Choose one of the options above
2. Generate or acquire the card images
3. Place them in the `Resources/cards/` directory
4. Generate or acquire the undo button images
5. Place them in the `Resources/` directory
6. Test the game to ensure all resources load correctly

## Verification

After generating images, verify you have:

- [ ] 52 card images in `Resources/cards/` (13 cards × 4 suits)
- [ ] 3 undo button images in `Resources/`
- [ ] All images are PNG format
- [ ] All images follow the naming convention
- [ ] Images are the correct dimensions (or close to recommended sizes)

## Troubleshooting

**Issue**: Images not loading in game
- Check file paths are correct
- Verify file names match exactly (case-sensitive on some systems)
- Ensure images are in PNG format
- Check Cocos2d-x resource search paths

**Issue**: Images appear pixelated
- Increase image resolution
- Use vector graphics and export at higher DPI
- Enable texture filtering in Cocos2d-x

**Issue**: Images have wrong aspect ratio
- Verify image dimensions match card size in level config
- Adjust level config card size to match image dimensions
- Use image editing software to resize maintaining aspect ratio
