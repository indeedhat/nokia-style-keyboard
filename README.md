# Nokia style keyboard
This keyboard was designed as an accessibility device for a friend who cannot
use a standard keyboard because of physical disability and wanted a better option
than the on screen keyboard.

## Key map
characters are in press order
| key | characters | Notes |
| --- | ---        | ---   |
| 1   | . , ? ! \ " ( ) @ / : _ - + & % * = < > $ | |
| 2   | a b c | |
| 3   | d e f | |
| 4   | g h i | |
| 5   | j k l | |
| 6   | m n o | |
| 7   | p q r s | |
| 8   | t u v | |
| 9   | w x y z | |
| 0   | " " | Its just the space bar|
| *   | N/A | This is the backspace key |
| #   | N/A | This key toggles between typing model (Lower Case, Upper Case, Numbers)<br />Press and hold to toggle [Immediate Feedback Mode](#Immediate Mode) |
| Enter  | N/A  | This is the enter key |

## Button layout
<svg width="240" height="260" viewBox="0 0 240 260" xmlns="http://www.w3.org/2000/svg">
  <style>
    .key {
      fill: #f2f2f2;
      stroke: #333;
      stroke-width: 1.2;
    }

    .label {
      font-family: Arial, sans-serif;
      font-size: 14px;
      text-anchor: middle;
      dominant-baseline: middle;
      fill: #000;
    }

    .container {
      fill: none;
      stroke: #333;
      stroke-width: 2;
    }
  </style>

  <!-- Shallow capsule container -->
  <rect class="container"
        x="20" y="10"
        width="200" height="240"
        rx="90" ry="35" />

  <!-- Reduced vertical spacing -->
  <!-- Old y: 60 / 120 / 180 / 240 -->
  <!-- New y: 55 / 100 / 145 / 190 -->

  <!-- Row 1 -->
  <ellipse class="key" cx="75"  cy="55"  rx="20" ry="14"/>
  <ellipse class="key" cx="120" cy="55"  rx="20" ry="14"/>
  <ellipse class="key" cx="165" cy="55"  rx="20" ry="14"/>

  <text class="label" x="75"  y="55">1</text>
  <text class="label" x="120" y="55">2</text>
  <text class="label" x="165" y="55">3</text>

  <!-- Row 2 -->
  <ellipse class="key" cx="75"  cy="100" rx="20" ry="14"/>
  <ellipse class="key" cx="120" cy="100" rx="20" ry="14"/>
  <ellipse class="key" cx="165" cy="100" rx="20" ry="14"/>

  <text class="label" x="75"  y="100">4</text>
  <text class="label" x="120" y="100">5</text>
  <text class="label" x="165" y="100">6</text>

  <!-- Row 3 -->
  <ellipse class="key" cx="75"  cy="145" rx="20" ry="14"/>
  <ellipse class="key" cx="120" cy="145" rx="20" ry="14"/>
  <ellipse class="key" cx="165" cy="145" rx="20" ry="14"/>

  <text class="label" x="75"  y="145">7</text>
  <text class="label" x="120" y="145">8</text>
  <text class="label" x="165" y="145">9</text>

  <!-- Row 4 -->
  <ellipse class="key" cx="75"  cy="190" rx="20" ry="14"/>
  <ellipse class="key" cx="120" cy="190" rx="20" ry="14"/>
  <ellipse class="key" cx="165" cy="190" rx="20" ry="14"/>

  <text class="label" x="75"  y="190">+</text>
  <text class="label" x="120" y="190">_</text>
  <text class="label" x="165" y="190">#</text>

  <!-- Enter key -->
  <ellipse class="key" cx="120" cy="230" rx="55" ry="14"/>
  <text class="label" x="120" y="230">Enter</text>
</svg>

## Immediate Mode
Immediate mode is designed to give you immediate visual feedback as you type,
the type symbol will change in real time as you cycle through the symbols for
the key.

When enabled you will see the current letter state for you button press
for example when you press 2 twice it will first type an "a" then 
replace it with a "b" in real time

When disabled you will get no feedback until the key timeout is reached and
the final character is actually typed
