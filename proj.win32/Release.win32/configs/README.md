# Level Configuration Files

This directory contains JSON configuration files for each game level.

## Configuration Format

Each level configuration file should follow this structure:

```json
{
  "levelId": 1,
  "levelName": "Level 1",
  "playfield": [
    {
      "suit": "hearts|diamonds|clubs|spades",
      "face": "ace|2|3|4|5|6|7|8|9|10|jack|queen|king",
      "position": { "x": number, "y": number }
    }
  ],
  "stack": [
    {
      "suit": "hearts|diamonds|clubs|spades",
      "face": "ace|2|3|4|5|6|7|8|9|10|jack|queen|king",
      "position": { "x": number, "y": number }
    }
  ],
  "topCardPosition": { "x": number, "y": number },
  "cardSize": {
    "width": number,
    "height": number
  },
  "animationDuration": number (milliseconds)
}
```

## Fields Description

- **levelId**: Unique identifier for the level
- **levelName**: Display name for the level
- **playfield**: Array of cards in the table area (桌面区域)
- **stack**: Array of cards in the hand area (手牌区域)
- **topCardPosition**: Position where the top card should be displayed
- **cardSize**: Dimensions of card sprites
- **animationDuration**: Duration of card movement animations in milliseconds

## Coordinate System

- Origin (0, 0) is at the bottom-left corner
- Design resolution: 1080x2080
- Playfield area: 1080x1500 (top portion)
- Stack area: 1080x580 (bottom portion)

## Card Suits

- `hearts` - 红桃 ♥
- `diamonds` - 方块 ♦
- `clubs` - 梅花 ♣
- `spades` - 黑桃 ♠

## Card Faces

- `ace` - A (rank 1)
- `2` through `10` - Number cards (rank 2-10)
- `jack` - J (rank 11)
- `queen` - Q (rank 12)
- `king` - K (rank 13)

## Example Levels

- `level_1.json` - Tutorial level with basic card layout
- Additional levels can be added following the same format
