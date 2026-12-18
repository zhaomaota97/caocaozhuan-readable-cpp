# Function ledger

| Native address | Behaviour | C++ implementation | State |
| --- | --- | --- | --- |
| `0x0040EB54` | Wrap the text-layout X coordinate into the inclusive horizontal range | `move_text_x` | `differential-verified` |
| `0x0040EB97` | Clamp the unsigned text-layout Y coordinate to the bottom bound | `move_text_y` | `differential-verified` |
| `0x0040EBD7` | Move the text-layout cursor to X then Y | `move_text_to` | `differential-verified` |
| `0x0040EBFC` | Wrap the saved start-of-line X coordinate | `move_text_line_start_x` | `differential-verified` |
| `0x0040EC3F` | Commit the line start and conditionally advance Y | `advance_text_line` | `differential-verified` |
| `0x0046F9BA` | Place a floating window from cursor and desktop metrics | `place_floating_window` | `cxx-draft` |

The text-layout group has also passed 25 native differential vectors recorded
in `verification/native-text-layout-cursor.json`. The floating-window function
still has boundary tests only and remains a draft.
