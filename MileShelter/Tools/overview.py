"""Arrange the four gameplay frames without filtering or exposure changes."""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

folder = Path(__file__).resolve().parents[1] / 'Shots'
sheet = Image.new('RGB', (1968, 1312), '#111517')
draw = ImageDraw.Draw(sheet)
font = '/System/Library/Fonts/Menlo.ttc'
draw.text((32, 25), 'N I T E     /     HOLLOW CREEK      +      MILE 0', fill='#e7dabe', font=ImageFont.truetype(font, 34))
for i, key in enumerate(('sign', 'woods', 'evening', 'night')):
    x, y = 20 + 972 * (i % 2), 95 + 606 * (i // 2)
    shot = Image.open(folder / (key + '.png')).convert('RGB')
    sheet.paste(shot.resize((956, 538), Image.Resampling.LANCZOS), (x, y))
    draw.text((x+14, y+550), ('01  /  ARRIVAL', '02  /  UNDERSTORY', '03  /  THE PORCH', '04  /  ROADSIDE')[i], fill='#dcb377',font=ImageFont.truetype(font, 22))
sheet.save(folder / 'Overview.jpg', quality=94)
