# Function ledger

| Native address | Behaviour | C++ implementation | State |
| --- | --- | --- | --- |
| `0x00413911` | Read two selector-`2` words and one selector-`5` text pointer; return `5` for either low-word `0x8000` sentinel or the `0x80000000` source sentinel; return `1` without copying outside mode three or for a second word of `0xFFFF`; otherwise copy through `0x004179A5` into a `0x404`-byte buffer and dispatch it with both low words through `0x00459777`, then return `1` | `dispatch_action_status_text` | `differential-verified` |
| `0x00413D13` | Read selectors `0x2D`, `0x0C`, `0x1A`, `0x1C` and `0x15`, rejecting every low-word `0x8000` with `5`; for selector-`0x2D` low words zero through three apply the matching byte selector through `0x0040BBD0`, replacing a `0xFFFF` first, second or third source with zero and storing case three at `0x004B3D08`; every surviving path sets transition bit two and returns `2` | `update_action_status_selection` | `differential-verified` |
| `0x00413EFB` | Read two selector-`4` dwords, selector `0x10` and two selector-`0x26` words, rejecting each string sentinel and every low-word `0x8000` with `5`; normalize `0xFFFF` sides to zero; in mode three call `0x00456140` with kind `0x1A` and both sides for selector-`0x10` low word zero or call `0x004567C1` with flag zero and the first side for low word one; return `1` | `dispatch_action_status_placement` | `differential-verified` |
| `0x00417826` | Read side selector `0x26`, action selector `0x4D` and value selector `0x26`, rejecting every low-word `0x8000` with `5`, then dispatch fixed receiver `0x004B3C80` with both low words and the action low byte through `0x00448394` and return `1` | `dispatch_sequence_effect_command` | `differential-verified` |
| `0x004178C6` | Read side selector `0x26`, action selector `0x4E` and value selector `0x26`, rejecting every low-word `0x8000` with `5`, then dispatch fixed receiver `0x004B3C80` with both low words and the action low byte through `0x0044847B` and return `1` | `dispatch_sequence_effect_clear_command` | `differential-verified` |
| `0x00448394` | Select first as `receiver + 4 + (side != 0)*0x2C` and second as the opposite slot, always reset first, then dispatch action bytes `0/1` to the shared flag-zero/flag-one operation and bytes `2/3/4` to their distinct value operations; other action bytes stop after the reset | `apply_sequence_effect_command` | `differential-verified` |
| `0x0044847B` | Select the two opposite receiver slots; action `0` resets first and calls its value operation, action `1` resets first and calls the second value operation, action `2` calls the pair operation without reset, and other action bytes preserve the address selection without any child call | `apply_sequence_effect_clear_command` | `differential-verified` |
| `0x00417315` | Read selector-`5` text and reject sentinel `0x80000000`, read three selector-`0x26` words and reject every low-word `0x8000` with `5`, normalize each `0xFFFF` word to zero, copy through `0x004179A5` into a `0x404`-byte buffer and draw fixed receiver `0x004B2B98` through `0x004327EF` before returning `1` | `dispatch_positioned_sequence_text` | `differential-verified` |
| `0x00413C56` | Read selector `2` and selector `0x27`, rejecting either low-word `0x8000` sentinel with `5`; return `1` outside mode three; otherwise resolve the action-record low-word index through `0x00477ADC` and, unless it returns `0xFF`, store selector-`0x27`-is-nonzero at unit-record `+0x20` through `0x00418CB0` and return `1` | `update_unit_identity_from_action` | `differential-verified` |
| `0x00417068` | Read selector `0x34` and selector `4`; reject low-word `0x8000` and dword `0x80000000` with `5`; outside mode three or for selector low word `0xFFFF/2` return `0`; for selector zero require the byte value to exceed fixed byte `0x004B3D0A + 1` before storing at `0x004B3D0B`, for selector one add with byte wrap, and for every other valid selector dispatch fixed state `0x004B3D08` through `0x00449ECA` and return `1` | `update_dialog_configuration_value` | `differential-verified` |
| `0x00415E31` | Read record identity and bytes `+4/+5` through selector `4`, kind through `0x2B`, and candidate state through `0x26`; reject each distinct sentinel with `5`; for an unoccupied record, store both selector low bytes and replace state `+8` with bit `2` for a non-`0xFFFF` candidate plus the recovered kind flag; return `1` after every valid selector sequence | `update_action_candidate_record` | `differential-verified` |
| `0x00412230` | Clear `0x100` indexed command dwords, reset status objects, mark all `0x73` nested records at fixed scene state `0x00492F90` with identity `0xFFFF` and field `+8` zero, copy fixed candidate indices from `0x0048B350` into matching records until `0xFFFF`, and return `1` | `initialize_action_candidate_state` | `differential-verified` |
| `0x00415B45` | Read selector `0x2E`; return `5` for low-word `0x8000`; otherwise read selector `4` as a candidate limit and return `5` for dword `0x80000000`, load five selector-`0x38` preferred and five selector-`0x39` excluded values, replace zero with one and store the low byte, then close fixed status windows `0x00496F38` when the selector low word is zero or initialize them with wait zero otherwise and return `1` | `load_sequence_candidate_preferences` | `differential-verified` |
| `0x00413B3D` | Parse selector `4` and selector-`5` text; reject low-word `0x8000` and dword `0x80000000`; copy through `0x004179A5`, derive zero-saturating `side-1` through `0x0047FAD0`, store it at fixed state byte `0x06`, and show the byte selector with copied text through `0x0040B940` | `show_selected_startup_action_text` | `differential-verified` |
| `0x00417143` | Parse identity selector `2` and X/Y selector `4` words; reject low-word `0x8000` and identities at or above `0x200`, otherwise show fixed `0x004B2B98` through `0x004331BE` with the coordinate low words | `show_selected_unit_frame` | `differential-verified` |
| `0x004171FF` | Parse identity selector `2` and target X/Y selector `4` words; reject low-word `0x8000` and identities at or above `0x200`, otherwise move fixed `0x004B2B98` through `0x00432AF4` with zero-extended coordinate low words | `move_selected_unit_frame` | `differential-verified` |
| `0x004175FC` | Parse side selector `0x26`, string selector `5` and action selector `0x4C`; reject low-word `0x8000` sides/actions and dword `0x80000000` strings; copy through `0x004179A5`, then reveal fixed `0x004B3C80` through `0x00449480` with the low-word side and low-byte action | `reveal_selected_sequence_text` | `differential-verified` |
| `0x00417701` | Parse side selector `0x26`, string selector `5` and second mode selector `0x26`; reject low-word `0x8000` sides/modes and dword `0x80000000` strings; copy through `0x004179A5`, then draw fixed `0x004B3C80` through `0x004431AF` with both low words | `draw_selected_sequence_text` | `differential-verified` |
| `0x00415D92` | Read selector `0x04`; return `5` for the dword sentinel `0x80000000`; otherwise load five selector-`0x38` words into preferred table `0x004B09F0`, five selector-`0x39` words into excluded table `0x004B0A04`, run `0x0041856A` and return `1` | `load_sequence_candidate_tables` | `differential-verified` |
| `0x00416FD8` | Read command selector `0x4A`; return `5` for low word `0x8000`, otherwise preserve the high nibble of fixed byte `0x004B0781`, merge the command word, clear bit `0x10` in the preserved value when the low command byte is `0xFF`, store through `0x00418D40` and return `1` | `update_scene_control_flags` | `differential-verified` |
| `0x0044268C` | Pack the two coordinate bytes, call target availability with the unchanged receiver and packed pair, then write X to receiver `+9`, Y to `+10` and `0xFF` to `+8` when availability is nonzero or both bytes are inside globals `0x004B422C/0x004B422D` | `place_unit_coordinate_if_available` | `differential-verified` |
| `0x00460BCB` | Select surface `9`, configure mode `7`, retain a frame, move the fixed `0x00492F38` text cursor to `1/2`, set primary/tail colors `0x1F/0x12`, format the supplied byte string, compute `text_length*8+0x10` with 32-bit wrapping, fill the fixed frame in mode `1` with color `0x3A`, release the frame and restore surface `0` | `draw_popup_text_body` | `differential-verified` |
| `0x00443534` | Center the fixed `0x40`-square `VS` marker in receiver fields `+0x68/+0x6C/+0x70/+0x74` with unsigned half-extents and 32-bit wrapping, retain a frame, draw passes `3/0x1F`, `2/0x18` and `1/0x15`, configure surface `4/0x12/0`, draw the centered marker with flags `0/1/0`, and release the frame | `draw_dialog_pause_position_marker` | `differential-verified` |
| `0x00443773` | Select record `+0x04` or `+0x30`; at state zero draw its stripped non-digit name in a width-derived rectangle with side-specific outline/surface colors; otherwise set surface `4`, shadow on, color `0x12`, tail `0`, move by `((record[4]+0x20)>>3)-(width>>1)` and side-specific Y, render the selected action status, and clear the shadow | `draw_dialog_pause_selection` | `differential-verified` |
| `0x00435900` | Map unit indices above `0x72` to `0xFF`; for the remaining in-range indices, map configuration byte `0x0C == 3` to `0xFF`; then write the marker into the fixed `0x004AEB38` layer at `0xC80 + x + y * 0x004B422C` with 32-bit wrapping | `write_unit_occupancy_marker` | `differential-verified` |
| `0x004431AF` | Select the front/back record, header and tile pointers with 32-bit arithmetic; an empty first text byte restores the front `0x270`-by-`0x80` strip or back strip at `y+0x100`; otherwise configure surface `4/0x12/0`, frame the side-selected two-byte icon plus two `0x10`-by-`0x40` rails and rectangle, choose mode `3` or the global action byte, and page through the text by up to three `0x14`-spaced rows, sending `WM_LBUTTONDOWN`, setting surface `4`/color `0x1F`, advancing the cursor by each native render count, showing the fixed cursor tracker and applying the mode `0/1/2` delays `5/12/20` before the final cursor show | `draw_dialog_pause_text_panel` | `differential-verified` |
| `0x00449480` | Return before every side effect when receiver dword `0` is clear; select record `+0x04` or `+0x30` and publish record byte `+0x0C`; resolve the icon slice at record byte `+0x0D * 0x6300 + 0x4800` and buffers `0x37800/0`; magnify a `0x30`-square icon; configure surface `4/0x12/0`; for shades `0x10` through `1`, copy `0x2400` bytes, tint the `0x60`-square scratch image, blit at record `+0x20` and receiver `+0x80`, and wait one tick; wait five ticks; dispatch through `0x00448524` only for a nonzero low-byte action; finally run `0x004431AF` with first `1` | `reveal_dialog_pause_panel` | `differential-verified` |
| `0x004486F4` | Initialize the temporary resource and retain a frame; draw the `0x270`-by-`0x180` pause background; run the 12-line outer and 8-line inner outline passes with their exact decreasing and increasing color ramps, including the final-pass `0x13/0x14/0x15/0x16/0x19/0x1C` sequence; release; copy global byte `0x004B0774` to receiver `+0x64`; forward CD track `10`; wait `10`; draw the front record and panel, centered label, back record and panel with waits `0x14/0x14/0x4B`; load and decode `LOGO.E5` entry `5` into `0x004AAB68` and draw it full-screen; run the second outline, redraw both records and both state-one panels; release; capture the full pause frame and capture the `0x270`-by-`0x80` strip from `0x004AE4C8+0x24000` to the secondary rectangle at `y-0x10`; destroy the temporary resource | `run_dialog_pause_transition` | `differential-verified` |
| `0x00417535` | Parse two selector-2 words, return `5` when either low word is `0x8000`, return `0` unless both words are below `0x200` and distinct, otherwise build the fixed `0x004B3C80` dialog pause pair and return `1` | `request_dialog_pause_actions` | `differential-verified` |
| `0x004495F8` | Resolve both action records through `0x004A1B68` stride `0x48` and both unit identities through `0x00477ADC`; stop before unit-dependent initialization if either identity is `0xFF`; otherwise store unit pointers to `0x004B2C50` and derive the pause, inner-dialog and centered rectangles from signed viewport dimensions divided by `0x30`, including byte narrowing, truncating signed halves, unsigned midpoints, 32-bit wrapping and the two mask-8 results | `initialize_dialog_pause_layout` | `differential-verified` |
| `0x004498E0` | Clear both pause action images through `0x0043FD34`, zero the receiver active dword, run the `0x1E`-iteration cursor hold, refresh the fixed `0x004B4250` map region, forward the byte track to `0x004B69B8`, and when `0x0043FF54` is nonzero draw the two byte-indexed unit fields as a delayed card before storing byte `+0x2D` plus receiver dword `+0x84` into the second action digit with 32-bit wrapping | `finalize_dialog_pause_layout` | `differential-verified` |
| `0x0044999F` | Order the two action indices using `0x0041A190`, `0x00477ADC` over the first action and `0x00406710` over that unit; exchange when the first record is clear, the second is clear, or the first unit class is not below `0x23`; store the pair at `+0x0C/+0x38`, initialize through `0x004495F8`, then on success run `0x004486F4`, set bytes `+0x12=1/+0x3E=3` and refresh both images with states `1/0` | `build_dialog_pause_pair` | `differential-verified` |
| `0x004490DA` | Select the front or back dialog record, derive its compact/standard inset, copy source buffer `0x1C000` or `0x20000` into `0x18000`, reload and grayscale that buffer, draw the `0x270`-by-`0x180` pause backdrop, recursively shade the selected record, blend the opposite record, restore and blit the saved pixels, then compare compact values and compute the native row width with the repeated saturating subtraction and palette-word doubling | `draw_pause_record_transition` | `differential-verified` |
| `0x00443A0D` | Select the front or back `0x2C`-byte record by nonzero side, configure primary surface `4/0x1F/0`, retain a frame, draw the cached record image, and when shading is requested, capture `0x40`-by-`0x50`, reload the `0x14000` buffer, grayscale it, reload and redraw it, then release the frame | `draw_dialog_record_surface` | `differential-verified` |
| `0x00443653` | Derive the centered `0xF0`-by-`0x60` pause-label rectangle from the receiver's `+0x68/+0x6C/+0x70/+0x74` bounds with unsigned wrapping midpoint arithmetic; draw the fixed `0x0048E0F4` label through three shadow passes at widths and colors `3/0x1F`, `2/0x18`, `1/0x15`; configure secondary surface `4/0x12/0`; draw through a four-dword rectangle pointer with half-width `0x30`; then release the frame | `draw_centered_pause_text` | `differential-verified` |
| `0x00448FF5` | Restore the pause screen with wait `0x14`, frame retain, primary surface `4/0x1F/0`, fixed `0x004AAB68` lookup and `0x270`-by-`0x180` backdrop; redraw records `receiver+0x30` and `receiver+4`, release, draw the centered pause label, wait `0x14`, retain and redraw both records, release, then wait `10` | `restore_pause_screen` | `differential-verified` |
| `0x00445943` | Select CD track `0x14`, magnify four `0x900`-stride unit frames into `0x4000` buffers, alternate six-frame display groups across image base and base plus `0x8000`, reverse the two `+0x4800/+0x5100` unit sources through `0x43800`, write two final unit frames, then alternate the last two six-frame groups with the native `4/8/10` waits | `animate_mixed_unit_icon_sequence` | `differential-verified` |
| `0x00444EEA` | Resolve the linked record icon and decode `UNIT_SPC.E5`; select CD track `0x15`; magnify four `0x30` special frames including one 16-bit row reversal and the extra `0x2400` frame; play 17 alternating frames, nine left and nine right motion frames with their transition holds, three unit frames with eight right and four left steps, then decode `UNIT_ATK.E5` and play 20 left and 18 right `0x80` frames with exact waits `2/4/8/0x14/0x28` before destroying the resource | `animate_detailed_unit_special_attack_sequence` | `differential-verified` |
| `0x004446D1` | Decode and magnify four `UNIT_ATK.E5` frames with conditional `0x40`-square reversal, play sound `7` with restart `1`, draw the complete sequence twice, wait two ticks after each `0x80` frame, then destroy the resource | `animate_repeated_unit_attack_sequence` | `differential-verified` |
| `0x00443DFF` | Resolve the linked record icon, open and decode `UNIT_SPC.E5` into `0x37800`, magnify source `0x39C00` from `0x30` to `0x60`, play sound `8` with restart `1`, draw, then destroy the resource | `draw_loaded_unit_special_icon` | `differential-verified` |
| `0x00443F51` | Resolve the linked record icon, decode `UNIT_SPC.E5` into `0x37800`, reverse source `0x38A00` into `0x43800` when byte `0x0E` is one, magnify and draw the `0x30` source, then close and destroy the resource | `draw_reversed_loaded_unit_special_icon` | `differential-verified` |
| `0x004440F1` | Resolve the linked record icon, decode `UNIT_SPC.E5` into `0x37800`, magnify image base `0x39300` from `0x30` to `0x60`, play sound `8` with restart `1`, draw, then destroy the resource | `draw_overlay_loaded_unit_special_icon` | `differential-verified` |
| `0x004442EA` | Resolve the linked record icon, decode `UNIT_ATK.E5` into `0x37800`, optionally reverse the `0x40` source at `0x3F800` into `0x43800`, magnify to `0x80`, play sound `8`, draw at state X and receiver Y minus `0x10`, then destroy the resource | `draw_large_unit_attack_icon` | `differential-verified` |
| `0x00444496` | Decode four `UNIT_ATK.E5` frames at source stride `0x1000`, optionally reverse each `0x40` frame through `0x43800`, magnify into four `0x80` image slots, play sound `7` with restart `1`, draw each frame with a one-tick wait, then destroy the resource | `animate_unit_attack_frames` | `differential-verified` |
| `0x00448524` | Select the front or back `0x2c`-byte icon-state record from a nonzero side argument, select the opposite record as the overlay bitmap, mask the action to its low byte, and invoke exactly one of sixteen entries; values above fifteen return without a call | `dispatch_dialog_icon_action` | `differential-verified` |
| `0x00444CCF` | Toggle state byte `0x0E` between one and three, refresh the linked record with zero or one, resolve the `0x4800` plus unit-times-`0x6300` icon, magnify `0x30` to `0x60`, play sound six with restart one, draw and release | `toggle_dialog_icon_state_record` | `differential-verified` |
| `0x00444BBF` | Magnify two alternating `0x5100`-based frames into two `0x4000`-byte slots, play sound eight, and draw each frame six times with an eight-tick wait after every update | `animate_alternating_dialog_icon` | `differential-verified` |
| `0x00444DAD` | Magnify two `0x2400`-based frames, play sound six, and move four eight-pixel steps in the direction selected by byte `0x0E`, holding each frame for two draws with a one-tick wait | `animate_dialog_icon_short_step` | `differential-verified` |
| `0x00444939` | Magnify two `0x2400`-based frames, play the linked record's action-class sound, and move four inverse eight-pixel steps with two draws per frame and a one-tick wait | `animate_dialog_icon_action_short_step` | `differential-verified` |
| `0x00444A7C` | Magnify two `0x2400`-based frames, repeat linked action-class lookup and sound for each four `0x18`-pixel step, and hold each frame for two draws with a one-tick wait | `animate_dialog_icon_action_long_step` | `differential-verified` |
| `0x00443CE6` | Resolve the shared icon buffer and resource slice `0x4800` plus unit byte `0x0D` times `0x6300`, magnify the `0x30`-by-`0x30` source into `0x60`-by-`0x60`, play sound `8` with restart `1`, retain a frame, draw the supplied overlay and icon through the verified dialog blits, then release the frame | `draw_dialog_icon_variant_zero` | `differential-verified` |
| `0x00443D8D` | Resolve the shared icon buffer, clear exactly `0x4000` bytes, retain a frame, draw the supplied overlay, blit the empty `0x60`-by-`0x60` icon at bitmap-header X and receiver Y through the verified dialog path, then release the frame | `draw_empty_dialog_icon` | `differential-verified` |
| `0x00444243` | Resolve the shared icon buffer and resource slice `0x5100` plus unit byte `0x0D` times `0x6300`, magnify the `0x30`-by-`0x30` source into `0x60`-by-`0x60`, play sound `8` with restart `1`, retain a frame, draw the supplied overlay and icon through the verified dialog blits, then release the frame | `draw_dialog_icon_variant_eleven` | `differential-verified` |
| `0x004036F9` | Read signed camera origins at `+4` and `+8`, truncate each by `0x30` toward zero, add them to the signed tile coordinates with 32-bit wrapping, index the fixed tile container by row times byte `0x004B422C`, retain the render frame before lookup, draw the 0x30-by-0x30 bitmap at `x*0x30` and `y*0x30+0x38` with state zero, then release the frame | `draw_action_form_tile` | `differential-verified` |
| `0x0040379B` | Dereference the action record at `receiver+8`, resolve the selected unit entry and current `+0x10` field, execute every unsigned projected/saturated threshold branch, conditionally double the selected factor when the entry equals word `0x00492F90+0x3D06`, then multiply the low floored score by the factor and divide by ten | `action_panel_score_bar_action_score_bars_slot_1` | `differential-verified` |
| `0x0040397D` | Require `receiver+0x600`, suppress on a nonzero condition class from action triple zero, derive native factors 1/2/3 from the selected `+0x84` and `+0x254` fields and receiver/entry bytes, then scale the floored receiver action score with unsigned division by ten | `action_panel_score_bar_action_score_bars_slot_2` | `differential-verified` |
| `0x00403A85` | Gate on selected-unit byte `+5 == 0`, derive native factors 1/3/4, resolve the selected unit entry a second time, use the action record at that entry for the floored score, then multiply and divide by ten without consulting `receiver+8` as the score record | `action_panel_score_bar_action_score_bars_slot_3` | `differential-verified` |
| `0x00405CE6` | Pass `receiver+0xC` and the selected `0x004B2C50` unit record through `0x0043F631`, apply the exact unsigned three-times/two-times/one-times ratio bands, and preserve native upper EAX bits on the AL-only 1 and 100 branches | `action_condition_ratio` | `differential-verified` |
| `0x00405D69` | Pass the corresponding records through `0x0043F67F`, return marker-formatted 100 when `0x00407A09` finds marker `0x29` at `receiver+8`, otherwise apply the four ratio bands while preserving the marker call's upper EAX where the native code writes only AL | `action_condition_marker_ratio` | `differential-verified` |
| `0x00451AB5` | Store four arguments and the fixed zero/`0xFF`/`0xFFFF` fields in native order, derive pixel extents from map bytes `0x004B422C` and `0x004B422D`, choose origins with signed minima against the width and height-plus-`0x38`, and set marker byte `+0x1B85` | `initialize_map_camera` | `differential-verified` |
| `0x0045461C` | Save object bytes `+0x54` and `+0x55`, invalidate both to `0xFF`, choose the native saturating one-pixel inset and one/three/five-cell refresh extent from byte `+0x61`, skip `0x00453B48` when either adjusted byte remains `0xFF`, and always invoke `0x00476882` | `prepare_map_origin_motion` | `differential-verified` |
| `0x00454CEF` | Capture signed object pixel origins at `+4` and `+8` as truncating byte cells, call `0x0045461C`, then move both byte origins toward the requested low bytes in the native one-to-four-cell steps while invoking `0x00454B7E` in mode zero after each step | `animate_map_origin` | `differential-verified` |
| `0x00454F10` | Read the selected unit record's packed coordinate, derive the current origin and viewport extent bytes using signed truncating division by `0x30`, move each byte origin until the signed coordinate lies inside the viewport, return when both bytes are unchanged, and otherwise call `0x00454CEF` with the adjusted origin for a zero dword mode or `0x0045503F` with the original coordinate for every nonzero mode | `align_camera_to_unit` | `differential-verified` |
| `0x0045503F` | Read signed viewport extents at object `+0x14` and `+0x18`, divide each by `0x30` toward zero and narrow to a byte, subtract half the byte extent from the requested coordinate with unsigned zero saturation, clamp with the fixed map width and height using unsigned byte addition and wrapping subtraction, then set the resulting origin through `0x00454CEF` | `set_map_origin` | `differential-verified` |
| `0x00455123` | Read signed viewport pixel extents and narrow each `0x30`-division quotient to a byte, read the selected unit through `0x00403360`, center the requested pixel position with zero-saturating half-extent subtraction, clamp the byte origin against fixed map width and height, walk each axis with signed packed unit coordinates until the unit lies inside the viewport, and set the adjusted origin through `0x00454CEF` | `follow_map_unit` | `differential-verified` |
| `0x0044197B` | For unsigned action indices below `0x1A`, construct the `0xCC`-byte stack record buffer, load record `0x28A` plus the index through `0x0040C00D`, then forward that exact buffer and the original index to fixed receiver `0x004B5DF0` through `0x0045965D`; every boundary and wrapped index bypasses both calls | `restore_disabled_action` | `differential-verified` |
| `0x00441744` | Commit or clear the selected action-panel form through the exact mode-zero sound/alignment and mode-two map-configuration branches; refresh the receiver, restore the resident map from fixed state `0x004B3D08`, toggle the selected action, refresh the action image, and scan all `0x73` units for matching class records whose first status is zero or whose required second status read is four, resetting the class and status bytes in native order | `reset_action_state` | `differential-verified` |
| `0x00441488` | Configure the action-panel map preview, perform two update ticks with mode-zero variant display, mode-one variant display plus panel render, or mode-two item display plus selected-mode render, then preserve the record increment, map refresh, cursor early exit, four-tick delay and exact final cleanup sequence | `update_action_panel_run` | `differential-verified` |
| `0x004404BD` | Resolve the selected action record, selected unit and fixed camera; clamp and configure the 4-by-2 map region; render the status and class header; execute every mode-specific combat, probability, priority, action-value and item branch with the exact gauges and icons; then render mode-zero terrain/ownership/chance text or the secondary text panel before clearing the camera state and releasing the frame | `render_action_panel_default_render_slot_1` | `differential-verified` |
| `0x0043FE2C` | Reset and open `UNIT_MOV.E5`, decode the selected action icon into fixed container `0x004AE4C8`, copy the selected unit-class image, preserve and clear state bit eight before refreshing the action image, then destroy the resource | `prepare_action_movement_image` | `differential-verified` |
| `0x0043FD34` | Compare requested state with unit byte `+0xD` bit eight; on mismatch reverse the 48-by-96 and 48-by-48 atlas regions into fixed scratch container `0x004AF490`, copy `0x1200` and `0x900` bytes, then clear or set bit eight | `refresh_action_image` | `differential-verified` |
| `0x0043FCC9` | Return unless record byte `0xC` is two; otherwise subtract the signed camera pixel quotients from record bytes `+6/+7` and call `0x0045218F` for one cell with width and height one | `refresh_action_map` | `differential-verified` |
| `0x0043FBD0` | Store modes zero through three at object byte `+5`; for higher modes resolve the selected action record through `0x004430E0`, then call `0x0042F699` with mode zero, format pointer `0x0048E030` and the resolved record value | `choose_action_mode` | `differential-verified` |
| `0x0043F4D3` | Construct the cursor tile pair `0xFFFF/0xFFFF` and dispatch the low selector byte through `0x0043F38B` | `play_action_sound` | `differential-verified` |
| `0x0043F38B` | Mask the selector and packed coordinate dwords, return immediately for selector `0x14`, map `0xFFFF/0xFFFF` to action code `0x1E`, otherwise query `0x00435991`; map action codes `2`, `7`, `9`, `10` and `13` to sounds `0x1B`, `0x1A`, `0x1D`, `0x1C` and `0x1D`, select `0x18`, `0x19` or `0x17` from the remaining selector groups, and call `0x0047467A` with state `0x004B69B0` and restart zero | `play_action_tile_sound` | `differential-verified` |
| `0x0043E69F` | Configure the fixed camera from the selected unit tile, choose a `MEFF.E5` record by comparing one of six attributes or by the mode-six state-bit precedence with bit `0x80` taking total priority, load that effect into the fixed temporary scene, append one unit, present one zero-context finalized frame only when append succeeds, always destroy the scene, then toggle the record's action identity | `dispatch_unit_effect` | `differential-verified` |
| `0x0043E572` | Select a 48-by-48 sprite from fixed container `0x004AAB80` using record mask `0x0D`, predicate `0x0044015A`, native unit-class mapping, record bits `0x1E` and condition-mode parity, then return extent `unitIndex*0x6300 + class*0x900` | `select_unit_sprite` | `differential-verified` |
| `0x0045137C` | Copy unit pixels, apply terrain overlays for actions `1`, `2`, `7` and `9/10`, compose raw class-byte action-13 overlays with the reversed-row exception for class one, draw the composed sprite, then draw the centered action-13 status layer | `render_unit_image` | `differential-verified` |
| `0x0043EB1F` | Copy the selected unit sprite, apply the mask-2-and-4 tint and mask-`0x10` condition adjustment, delegate terrain composition through `0x0045137C`, and draw the exact bit-2/4/8 status texture and parity-position tree | `draw_map_unit` | `differential-verified` |
| `0x00451DBD` | When receiver byte `0x6E` changes, store the marker and rebuild the 48-by-48 alternating buffer at `0x126F`, then configure primary surface state `4`, color `0x1F`, tail zero and draw the buffer through `0x0047E09B` | `draw_map_marker` | `differential-verified` |
| `0x00451ECD` | Copy the fixed cursor cell bytes `0x54/0x55`, divide the supplied pixel coordinate into 48-pixel cells, and evaluate cursor mode zero's single cell, mode one's orthogonal arms, mode two's 3-by-3 square or mode three's five-cell axes plus 3-by-3 center | `select_map_cursor` | `differential-verified` |
| `0x00452744` | Select overlay texture offsets `0x8BC0 + (mode&3)*0x900`, `0xAFC0 + (mode&1)*0x900`, `0x1B5E0 + (mode&1)*0x900` or `0x1EC0` for bytes zero through three and draw it as one 48-by-48 state-4 bitmap | `draw_map_overlay` | `differential-verified` |
| `0x00450984` | Reject the all-zero change set before touching records, route byte-`+5` special units through the complete `0x00450036` card, otherwise draw the compact state-shadowed name/action/class line, two icons, a `0x98`-by-`0x30` captured card and two gauges, animate changing attack or movement values over five quarter steps, then wait four/eight ticks and refresh the map | `draw_action_unit_card` | `differential-verified` |
| `0x0045218F` | Resolve the camera-relative byte origin and five fixed container slices, retain the render frame, pump before every row and cell, suppress every draw for occupied cells, select the friendly/enemy marker path from fields `+0x64` and `+0x68`, render the map, fixed marker, overlay and fill layers, select the matching or generic cursor texture through `0x00451ECD`, dispatch unit index `+0xC80` through `0x0043EB1F`, advance by the map-width padding and release the frame | `render_map_region` | `differential-verified` |
| `0x00449CEC` | In non-editor modes below stage byte `0x3A`, hide the status UI, read the fixed `0x00496CA0` title, replace an empty or at-least-`0xFA`-byte title with the native fallback bytes, open the dialog with caption `0x0048E138`, release every render-frame lock, center the fixed map region and restore the status UI in native order | `show_status_region_dialog` | `differential-verified` |
| `0x0044A2FC` | While enabled at `+0x14`, pump one message, select surface `4`/mode `7`, configure state `0`/color `0x1F`, look up one of four `0xD8`-by-`0x32` minimap pictures from texture container `0x004AEB50` using the wrapping byte-frame stride `0x2A30` and base `0x1C7E0`, draw it at the origin, restore surface zero and advance the two-bit frame byte at `+0x18`; construct and destroy the local resource holder on both branches | `draw_map_picture_overlay` | `differential-verified` |
| `0x0044A3F6` | Store enable dword `1` at `+0x14`, reset the frame byte at `+0x18`, then hide fixed auxiliary window `0x004B5FDC` | `enable_map_picture_overlay` | `differential-verified` |
| `0x0044A421` | Clear the overlay enable dword at `+0x14` without changing the frame byte | `clear_u32` | `differential-verified` |
| `0x0044AC28` | Truncate signed camera coordinates by `0x30` to byte columns/rows, initialize the secondary checkerboard with `0x2D` for the friendly pass or `0x3F` for the enemy pass, scroll columns in caller order with a pump before every refresh, derive the 48/64-pixel border at `0x2D0`, render the fixed GBK stage label through colors `0x2A/0x24` or `0x3A/0x35`, render the friendly-only round label with the native `%2u` formatting and `0x1F/0x18` colors, wait for both deadlines, clear mask `6` from all `0x73` unit records unless suppressed, rebuild the map, set camera byte `+0x6D` to `0xFF` and replay the same scroll direction | `render_map_phase_transition` | `differential-verified` |
| `0x0044B046` | Construct and destroy the fixed `0x104`-byte item resource holder, count up to three slot bytes where `0xFF` is absent, render the GBK item banner with signed wrapping rectangle arithmetic, lay out up to three 240-pixel-wide cards with five 48-pixel texture tiles and native outline colors, decode `ITEM.E5` icons, draw masked icons through `0x451913`, configure the fixed text cursor, format the selected item record, then wait and delay in native order without changing absent slots | `render_item_card_overlay` | `differential-verified` |
| `0x0044B5A8` | Truncate signed camera width/height by `0x30` to byte columns/rows, initialize checkerboard `0x1F`, refresh paired columns inward with a pump before every draw plus the odd center, forward style `9` before deriving the 48/64-pixel border, render the battle or full-campaign GBK title and wait `10`/`20` ticks, render the fixed unification message or format the wrapping reward and invoke item cards, then set camera byte `+0x6D` to `0xFF` and refresh rows bottom-up before the final map refresh | `render_campaign_transition` | `differential-verified` |
| `0x0044BAC2` | Truncate signed camera width/height by `0x30` to byte columns/rows, initialize checkerboard `0x1F`, refresh paired columns inward with a pump before every draw plus the odd center, render the fixed GBK “开始作战” title with the `0x2D0`/48-or-64-pixel border threshold, wait `20` ticks, set camera byte `+0x6D` to `0xFF`, then refresh rows top-to-bottom before the final map refresh | `render_battle_begin_overlay` | `differential-verified` |
| `0x0044BD27` | Truncate signed camera width/height by `0x30` to byte columns/rows, initialize checkerboard `0x1F`, fill rows top-to-bottom, render the fixed GBK “胜利条件” heading with the native 32/48/64-pixel width selection, wrap the supplied text into thirty-byte lines with two leading spaces and consume line breaks, append the 20-tick `wsprintfA` turn-limit line from receiver byte `+3`, delay `20` ticks, set camera byte `+0x6D` to `0xFF`, and reveal rows top-to-bottom before the final map refresh | `render_victory_condition_overlay` | `differential-verified` |
| `0x0044C36B` | Query the fixed map-resource thread object through `0x47C521`, pump one window message after each active (`0`) result, and return immediately when the thread is no longer running | `wait_map_resource_thread` | `differential-verified` |
| `0x0044C38B` | Search configured unit records in `0..14` first; when absent, search `35..114` then `15..34` for caller argument zero or the reverse pair otherwise, stop at the first record whose `+0x0C` byte equals two and copy its two-byte name from `+6`, leaving both output bytes zero when no unit qualifies | `select_configured_unit_name` | `differential-verified` |
| `0x0044C601` | Snapshot the signed fixed-scene count at `+0x24`, service `0x004180C1` with receiver `0x00492F90` and one pushed zero, pump `0x0047EAC4`, and stop after any iteration whose fixed-scene `+0x08` field is zero | `poll_fixed_scene_count` | `differential-verified` |
| `0x0044C658` | Return one when receiver byte `+1` is nonzero; otherwise scan records `0x23..0x73` inclusive for configuration type `3` or `4`, query fixed scene word `0x00492F90+0x3D04` through `0x0044F7D0` with the untouched 32-bit identity, store one through `0x0044F840` and return one on a hit, or evaluate area mode five with six zero arguments and store one plus return one only when its byte result is zero | `evaluate_fixed_scene_unit_mode` | `differential-verified` |
| `0x0044C74D` | Return one when receiver byte `+1` is nonzero; otherwise scan records `0..0x23` inclusive for configuration type `3` or `4`, query fixed scene word `0x00492F90+0x3D08`, store one through `0x0044F880` and return one on a hit; otherwise use a zero/nonzero record-zero identity to select the no-friendly `0..0x0F` count path or area mode zero, storing one only when no friendly unit exists or the area byte result is zero | `evaluate_fixed_scene_secondary_mode` | `differential-verified` |
| `0x0044CC03` | Scan fixed unit records `0..0x72` in ascending order, select configuration type two, and reset each record whose dword at `+0x10` is zero through `0x00441744` with two zero arguments | `cleanup_inactive_units` | `differential-verified` |
| `0x00451913` | Select the fixed `0x38` or `0x28` camera inset from mode zero/nonzero, clip against the camera extent, configure the requested primary surface state, draw the supplied bitmap and restore primary surface state zero | `draw_map_offset_bitmap` | `differential-verified` |
| `0x0044A88A` | Read signed map widths from `0x004B4250 + 0x34/+0x38`, truncate each division by `0x30` to whole cells and multiply by six with 32-bit wrapping, select surface `3`/mode `7`, draw the full container bitmap, render reachable areas, clear saved-viewport flag `+0x51C`, refresh the viewport, release the frame, restore surface zero/color `0x12`, and activate the main game window | `initialize_map_render` | `differential-verified` |
| `0x0044A971` | Read camera origin `+0x14` and signed extents `+0x34/+0x38`, apply wrapping `((value - 1) * 6) / 0x30`, translate the popup origin with `ClientToScreen`, preserve `GetWindowLongA`/`AdjustWindowRect` ordering, clamp the right edge against the work area, clear state bytes `+0x508/+0x509`, perform the first `MoveWindow`, conditionally apply the exact `tmHeight + tmExternalLeading` second height correction, then load `SMLMAP.E5`, query container `0x004AF478` and decode the state low byte | `initialize_map_window` | `differential-verified` |
| `0x0044A436` | Select surface `3` and mode `7`, scan all `0x73` unit records, require configuration byte `+0x0C` to equal two, derive the color from the state byte through the at-most-three mapping, draw each outer six-pixel-cell rectangle, and for group zero records carrying both mask bits `2` and `4` draw the inset color-`0x2E` rectangle before configuring color `0x1F` and restoring surface zero | `draw_map_reachable_area` | `differential-verified` |
| `0x00460EC2` | While active, store the packed point, translate six-pixel minimap border movement from the old anchor, clamp both axes against the canonical rectangle, restore and recapture the border, reset and redraw after leaving bounds, and release capture only when the captured window matches | `drag_window_object` | `differential-verified` |
| `0x0044A6DB` | Select surface `3` and mode `7`, restore the previously captured viewport border when marked, recompute it from signed camera origin/extent and the two fixed byte offsets, capture the new border, mark it saved, then select surface zero | `refresh_map_viewport` | `differential-verified` |
| `0x004611FA` | When the auxiliary popup window is visible, retain a frame, configure color `0x12`, query the fixed container immediately before each of four one-pixel edge capture/restore operations, optionally draw the mode-one rectangle, configure color `0x1F`, and release the frame | `draw_map_viewport_border` | `differential-verified` |
| `0x00454B7E` | In mode one, subtract the signed current cell origin, clamp cells to zero and three times the fixed map dimensions, convert the resulting cells to wrapping `48`-pixel coordinates, retain and refresh the map region only when either pixel origin changes, and refresh the visible viewport when the auxiliary popup window is shown | `move_map_camera` | `differential-verified` |
| `0x00476715` | Unless editor mode three is active, map the low input byte through the original two integer divisions to a one-pixel-minimum progress width, select surface `4`, configure color `0x1F`, choose texture offsets `0x40/0` and `0xC0/0x40` at thresholds `0x10` and `0x55`, draw both seven-pixel-high segments through the `200`-pixel edge and refresh selector two | `render_alignment_progress_bar` | `differential-verified` |
| `0x0047631D` | Format both low input bytes through the fixed GB2312 turn-count template, compute the `0x80`-wide `MulDiv` ratio, select surface `0x13` in mode seven, retain a frame, expand palette texture offsets `0x1B4C0` and `0x1B550`, draw the full and proportional rectangles at global height minus one, configure and position the fixed text object with state `4`, color `0x12` and tail zero, draw the formatted buffer, release and restore surface zero | `render_turn_ratio_bar` | `differential-verified` |
| `0x00476612` | Unless editor mode three is active, center the supplied text using notice width `0x00486918`, select surface `0x13`, retain the frame, enter surface mode seven, expand the fixed palette, draw the measured rectangle, configure state `4`/color `0x1F`, drive the fixed text object with state `4`, color `0x12`, tail zero and the original text pointer, then release, select surface zero and refresh window selector one | `render_notice_window_text` | `differential-verified` |
| `0x0047650F` | Use the same native action-window text pipeline with width `0x00486908`, surface `0x12` and final selector zero, preserving the editor-mode early return, signed eight-unit centering and repeated width read before the rectangle | `render_action_window_text` | `differential-verified` |
| `0x004782E6` | Refresh the selected terrain record on `WM_INITDIALOG` through `0x477B62`, hide and reparent the two fixed companion windows to `0x4B6A68` on `WM_DESTROY`, forward static and button colours to the default/styled border renderers, and return zero for every message | `refresh_action_terrain_window` | `differential-verified` |
| `0x00478553` | Refresh the selected unit record on `WM_INITDIALOG` through `0x4783C1`, forward static and button colours to the default/styled border renderers, return one for those three handled messages and zero otherwise | `refresh_action_unit_window` | `differential-verified` |
| `0x00478641` | Forward action-panel dialog messages through fixed receiver `0x004B6C78` and `0x00464A97`, replacing the `WM_INITDIALOG` lParam with control `0x521` while preserving every other argument and returning the native dispatch result | `dispatch_action_panel_dialog` | `differential-verified` |
| `0x00477794` | Dispatch `WM_SETCURSOR` through the global hover lock and dialog-owner predicate, reset the lock on `WM_DESTROY`, initialize controls `0x582`/`0x583`/`0x584` through the three fixed trackers and selected `0x48`-byte record, forward static and button painting, and guard capture tracking plus row activation on mouse messages `0x200`/`0x202`/`0x205` with the native lock increment and restoration order | `action_detail_window_procedure` | `differential-verified` |
| `0x004775C6` | Compare the control ID with `0x56F`/`0x572`/`0x575`, select the matching system-color two-color draw when the low hover byte equals its index, or draw the mode-one border and resolve the global `0x48`-byte selected record for `0x00477697`; preserve the unused first stack argument | `render_window_hover` | `differential-verified` |
| `0x00477697` | Read record bytes `+0x30` and `+0x33`, match controls `0x58E`/`0x58F`, initialize a `0x26` render block, query the client rectangle, install colour/`100`/`100`, and render mode five with null text | `render_hover_record` | `differential-verified` |
| `0x0046146F` | Fill with system colour `15`, establish proportional texture bands through `0x0047FA40` in mode-selected order, format null text by mode, create the fixed GB2312 nine-point font, render through three clipped colour regions, then restore GDI state and destroy the temporary surface | `render_styled_text` | `differential-verified` |
| `0x0046D207` | Read the tracked handle at receiver `+4`, unlink it from the fixed `0x004B68E8` tracker map and clear the receiver field | `release_tracked_handle` | `differential-verified` |
| `0x0046E9DB` | Destroy the child at receiver `+0x0C` through `0x0046E77E`, then release and clear the tracked handle through `0x0046D207` | `destroy_window_chain` | `differential-verified` |
| `0x00470036` | Hide fixed windows `0x004B5FF8` and `0x004B5FFC`, reparent each to a freshly loaded `0x004B6A68` main window, then destroy the receiver window chain through `0x0046E9DB` | `detach_window_pair` | `differential-verified` |
| `0x0047024B` | Query item visibility through `0x00470664` and store the stack argument at receiver `+0x14` only when the zero-extended resource result byte is nonzero | `set_item_activation` | `differential-verified` |
| `0x00461DDC` | Format the cdecl variable arguments with `wvsprintfA` into an uninitialized native 256-byte stack buffer, ignore the formatter result, pass the buffer to `SetWindowTextA` and ignore that result | `format_window_text` | `differential-verified` |
| `0x00470E93` | Create resource `0x015B`, repeatedly requery the dialog and controls while applying the recovered control and parent resize deltas, center the parent, format fields `0x00472840`/`0x00473140` into control `0x059D`, and show the requery-owned dialog with command five | `resize_help_dialog` | `differential-verified` |
| `0x00470B00` | Recompute packed-width columns and packed-height pages, retain the proportional scroll position, reposition all fifty item slots while updates are locked, and publish the native scroll-info record | `layout_scroll_items` | `differential-verified` |
| `0x00470C62` | Clamp a requested scroll position, build the native scroll/client rectangles, call `ScrollWindowEx`, invalidate the end-boundary rows and update the scroll bar | `scroll_items_to` | `differential-verified` |
| `0x00470DF3` | Translate native scroll actions zero through seven, including signed low-16-bit action five, then dispatch to `0x00470C62` | `dispatch_scroll_action` | `differential-verified` |
| `0x004703F5` | Store the signed origin at receiver `0x18`/`0x1C`, then call `SetWindowPos` with no insert-after handle, zero size and flags `5` | `move_item` | `differential-verified` |
| `0x00470431` | Return zero dimensions for an invalid window; otherwise wrap-subtract the signed window rectangle edges, write width and height to the caller buffer and return that buffer | `measure_item` | `differential-verified` |
| `0x00470664` | Query resource `receiver[0x10] + 3` with wrapping arithmetic and return only the zero-extended low byte of the native result | `item_visible` | `differential-verified` |
| `0x004708F1` | Remove non-client borders from the target rectangle, apply signed native quotient/remainder correction against the measured item size, align modes one through eight in assembly order and reject zero dimensions or unsupported modes | `align_item_rectangle` | `differential-verified` |
| `0x004705D4` | Pass receiver offset `0x18`, mode one, the device context and window to native border renderer `0x0047128B` in the assembly-proven argument order | `draw_receiver_border` | `differential-verified` |
| `0x004705FA` | Initialize a zero point, translate it through `ClientToScreen` and the parent handle at receiver offset `0x04` via `ScreenToClient`, add receiver offsets `0x18`/`0x1C` with wrapping 32-bit arithmetic, then call styled-border renderer `0x0047158B` with mode one | `draw_parent_relative_border` | `differential-verified` |
| `0x0046E377` | Install vtable `0x004865E0`, recursively destroy the child at `+0x0C` through `0x0046E77E`, then call the base destructor at `0x0046279F` | `cleanup_draw_state` | `differential-verified` |
| `0x0046E77E` | Recursively destroy the non-null child at `+0x0C`, free it through `0x00473110` with flag one, clear `+0x0C`, run `0x0046E749`, then clear `+0x10` | `destroy_child_draw_state` | `differential-verified` |
| `0x0046E749` | If `+0x14` is nonzero, call `EnableWindow` on the handle at `+8` with false and clear `+0x14`, then unregister through `0x004628BE` | `disable_and_unregister` | `differential-verified` |
| `0x004744D4` | Read the CD device at holder `+4`, call `CDAudioStop(device, 0)`, clear the track dword at `+0x0C`, and preserve the imported function's full EAX result despite the void Ghidra signature | `stop_cd_audio` | `differential-verified` |
| `0x0047454C` | Read the CD device at holder `+4`, request playback-position bytes at `+0x1C`, `+0x1D`, `+0x1E` and `+0x1F`, then return `0xFFFFFFFF` on failure or the zero-extended minute byte | `get_cd_audio_playing_pos` | `differential-verified` |
| `0x00474AF0` | Read the current main game window, forward the three fixed confirmation fields, and preserve the native 32-bit result consumed by `0x00474BA7` and the title action path | `show_exit_confirmation` | `differential-verified` |
| `0x00474B0F` | Initialize the fixed 24-byte dialog receiver, replace a null second field with `0x0048E848`, open resource `0x0154` through the native dialog dispatcher, and return true exactly when the result equals `6` | `confirm_fixed_dialog` | `differential-verified` |
| `0x00474B59` | Push the three fixed dialog fields, load the current main game window from `0x004B6A68`, call resource-`0x0153` entry `0x00474B78`, and ignore its return value | `show_main_window_dialog` | `differential-verified` |
| `0x00474B78` | Initialize a 24-byte fixed dialog receiver, then open resource `0x0153` with parent, two value fields and final field while preserving the native dispatch EDX value | `show_fixed_dialog` | `differential-verified` |
| `0x00474BA7` | Return immediately when global `0x004B6A6C` is nonzero; otherwise request fixed confirmation values `0x0048E878`, `0x0048E860` and one, then on any nonzero full EAX result call auxiliary-window hiding before fixed runtime teardown | `request_program_exit` | `differential-verified` |
| `0x00474BD7` | Format the variadic text into a 128-byte stack buffer, then show the fixed error caption with flags `0x2030` for the main game window | `show_native_error_message` | `differential-verified` |
| `0x00474C11` | Use the same buffered formatting path, show the fixed confirmation caption with flags `0x2035`, and return true exactly when the native MessageBox result equals `4` | `confirm_native_message` | `differential-verified` |
| `0x0046254D` | Insert one window/holder tracker after the linked-list tail, reject duplicate window keys with zero, and preserve the native success return when allocation produces a null node | `register_window_tracker` | `differential-verified` |
| `0x0046280A` | Lazily allocate and clear the fixed window tracker map, store the window at holder `+8`, save the previous WNDPROC at `+4` while installing fixed procedure `0x00462934`, then register the holder | `install_window_tracker` | `differential-verified` |
| `0x00462934` | Resolve the supplied window in the global tracker map without a failure branch, invoke the tracked object's first virtual slot with the complete message arguments, and for message two unregister the tracker and clear its window field before returning the unchanged handler result | `route_tracked_window_message` | `differential-verified` |
| `0x004607FF` | Visit all `0x15` fixed window-table entries, send `WM_COMMAND` with WPARAM `0x9CBD` to entry two, hide every other entry with `ShowWindow(..., 0)`, then select surface zero while ignoring every native return value | `hide_fixed_window_sequence` | `differential-verified` |
| `0x004811A0` | Append a zero-terminated byte string to the first string in place, preserve the complete source bytes including embedded high values up to its first zero, and return the original destination pointer | `append_zero_string_build_game_path` | `differential-verified` |
| `0x00418E90` | Copy a non-null prefix into fixed global path buffer `0x496E28`, append the fixed backslash at `0x48B3FC`, always append the filename, preserve the buffer when the prefix is null, and return the buffer | `build_game_path` | `differential-verified` |
| `0x00418ED4` | Request up to `0x104` current-directory bytes through `GetCurrentDirectoryA`, ignore its result and join the fixed stack buffer with the filename through `0x00418E90` | `build_current_directory_path` | `differential-verified` |
| `0x00418F06` | Copy the fixed relative-directory string `.` and join it with the filename through `0x00418E90` | `build_relative_path` | `differential-verified` |
| `0x00418F5C` | Map mode words through the native jump table to read, write or read-write access, make seven `CreateFileA` attempts per path with share-read, `OPEN_EXISTING` and flags `0x80`, rebuild the path before every attempt, and fall back from current-directory to relative paths only for non-write modes | `NativeFileHandle::open_file_with_retry` | `differential-verified` |
| `0x00461B6A` | Resolve the immediate parent, initialize the point to zero, multiply the native `ClientToScreen`, `ScreenToClient` and `GetClientRect` results in order, add the translated X coordinate to the left/right fields and Y to the top/bottom fields, and return the wrapping 32-bit product | `get_client_rectangle_in_parent` | `differential-verified` |
| `0x00470686` | Route notification `0x214` exclusively through vtable `+0x28`; send mouse message `5` with `wparam` zero or two through `+0x2C`, including the native partial-register replacement of the first argument's low word; send command `0x115` through `+0x30`; then use base vtable `+0x04` on every non-exclusive path | `dispatch_window_message` | `differential-verified` |
| `0x00401000` | Copy the twenty-byte allocation descriptor, generate four native pointer tables with width-times-height or `0x300` steps, preserve cursor aliasing when a table overlaps `+0x294`, and return the resulting cursor or zero when already initialized | `initialize_allocation_layout` | `differential-verified` |
| `0x00401386` | Temporarily disable heap retry, allocate the requested block, store it in the next `+0xDFC` scene slot and restore retry before incrementing the `+0x319` count only on success; reject indices at or above `0x75` without calling either dependency | `register_scene_allocation` | `differential-verified` |
| `0x004017AF` | Insertion-sort the byte-counted adjacent eight-byte scene records at `+0x314`, ordering by each record's second dword and then its first dword, and swap both dwords as one record | `sort_scene_records` | `differential-verified` |
| `0x004018BD` | Clear and rebuild the one-dword flag for each counted scene record, scanning from the current record back through record zero with signed 32-bit wrapping X/Y bounds | `mark_scene_record_collisions` | `differential-verified` |
| `0x004019A4` | Clamp the requested record count to `0x74`, center X/Y pairs by the signed object width and height, reuse positive remaining byte capacity first, then register one allocation per remaining record and stop cleanly on a null allocation | `add_scene_records` | `differential-verified` |
| `0x004014F8` | Destroy existing scene members, preserve output/limit, open and decode the low-byte resource index with a temporary native record, apply unsigned stride division and wrapped allocation counters, ignore close/layout results and destroy the record exactly once on success or open failure | `load_scene_resource` | `differential-verified` |
| `0x00401C88` | Scan the low-byte requested ID list until `0xFF`, resolve each 16-bit record coordinate through the native ID table, convert it to a tile origin, add `0x18` to both signed coordinates, reject points outside the exclusive screen bounds with short-circuited extent queries, compact accepted entries and stop at exactly `0x74` total records before appending through `0x004019A4` | `add_scene_group_records` | `differential-verified` |
| `0x00401E3C` | Pass one stack argument by address to `0x00401C88`, consuming its low byte as the ID and returning the low byte produced by record insertion | `add_single_scene_group_record` | `differential-verified` |
| `0x0040205E` | Stop fixed sound object `0x004B69B0`, then restart it with flag one at the zero-extended scene byte `+0x10` plus `0x64` | `update_scene_sound` | `differential-verified` |
| `0x0040208B` | Select surface state zero, establish the move-all dword from layer zero, the selected descriptor flag or changed descriptor X/Y, frame once, process records in descending byte order, draw only when capture-only is zero, filter by collision unless moving all, apply wrapped descriptor-relative positions when moving all, release the frame and return the move-all dword | `present_scene_layer` | `differential-verified` |
| `0x00402221` | Capture one record selected by the low-byte index from its translated X/Y tail, scene width/height and indexed allocation pointer | `capture_scene_record` | `differential-verified` |
| `0x00419184` | Seek the receiver with the first argument and mode zero through `0x004191AF`, then read through `0x00419102` with the remaining arguments and preserve the read return value | `forward_default_read_at` | `differential-verified` |
| `0x00402805` | Read the `0x14`-byte scene header through `0x00419184` at receiver `+8` into receiver `+0x1C`, divide the wrapped duration at `+0x20` by `50` only on the exact-length path and return one, otherwise preserve the fields and return zero | `restore_scene_header` | `differential-verified` |
| `0x00402F21` | Compute the wrapped scene file size as `byte(+0x1C) * 0x14 + 0x14 + byte(+0x1D) * width * height + byte(+0x1E) * width * height + byte(+0x1F) * 0x300` | `scene_file_size` | `differential-verified` |
| `0x00402F7F` | Reset the scene object, store two state dwords, close and reopen the file through `+8`, exchange state to one and create the fixed `0x00402574` worker with the object as its parameter, setting priority two only for a non-null thread handle | `start_scene_file_thread` | `differential-verified` |
| `0x0040227F` | Resolve the low-byte layer descriptor, optional overlay below index `0x28`, primary/secondary image tables, record position and pixel allocation, then select combined layered drawing, blended drawing or plain framed two-pass drawing with exact byte masks and argument order | `render_scene_record` | `differential-verified` |
| `0x00403470` | Clear the complete `0x140`-byte scene-object store as two consecutive `0xA0`-byte table regions and return the original receiver | `initialize_scene_object_table` | `differential-verified` |
| `0x004034B0` | Visit all `0x28` pointer slots and release each first-table address immediately followed by the corresponding second-table address, including null addresses | `release_scene_object_table` | `differential-verified` |
| `0x004032F0` | Release both scene-object pointer tables, release the receiver only when bit zero of the delete flag is set, and return the untouched receiver pointer | `destroy_scene_object_table` | `differential-verified` |
| `0x004025AE` | Optionally wait for the owned thread, clear both five-dword ranges, exchange the state dword to zero, clear the remaining scalar state, destroy the nested object table, close the owned handle and restore both cached positions to `-1000` | `reset_scene_lifecycle` | `differential-verified` |
| `0x0040269B` | Exchange the primary state dword to `3`, then run the full reset path with thread waiting enabled | `terminate_scene_lifecycle` | `differential-verified` |
| `0x0040284F` | Return zero for a null owned thread, otherwise repeat message pumping, a 50 ms sleep and `GetExitCodeThread` while the code remains `0x103`, then clear the handle and return the final code | `wait_for_scene_thread` | `differential-verified` |
| `0x004096A0` | Query `GetDeviceCaps` capability 12 and create/delete a temporary `DISPLAY` DC only when the caller supplied no DC, without adding a failure check | `display_bit_depth` | `differential-verified` |
| `0x0040971D` | Destroy the prior surface, load resource type `2` by the low `16` bits of the identifier, lock the data into both pointer fields, then add the fixed header and format-selected palette size to the bits pointer | `load_bitmap_resource` | `differential-verified` |
| `0x0040979D` | Destroy the prior surface, allocate and initialize the native `0x428`-byte eight-bit DIB header and 256-entry palette, copy source rows, and clear both allocations on failure | `initialize_raw_surface` | `differential-verified` |
| `0x0040995F` | Update an initialized eight-bit surface's DIB width, inverted height and data size, repopulate its bitmap, and clear the three geometry fields when bitmap allocation fails | `resize_raw_surface` | `differential-verified` |
| `0x004099F5` | Query surface width and height, calculate the native signed four-byte row padding, release old bits, allocate the header data size with heap retry suspended, and copy rows into the padded bitmap | `populate_surface_bits` | `differential-verified` |
| `0x00409B08` | Reject null bitmap metadata or bits without changing the object, otherwise delete the old native bitmap and create/store a DIB bitmap | `initialize_surface_bitmap` | `differential-verified` |
| `0x0040A51C` | Create a temporary `DISPLAY` DC, compare the full 32-bit queried depth with the header's 16-bit bit count, rebuild through the matching native path, delete the DC and return the stored handle | `refresh_surface_bitmap` | `differential-verified` |
| `0x00409B6D` | Reject missing bitmap metadata or bits, otherwise delete the old bitmap, prepare selector-one bits, create a bitmap from queried height and width plus header planes and depth, store it and release scratch | `rebuild_surface_bitmap` | `differential-verified` |
| `0x0040A363` | Allocate the native surface-size scratch block with the heap retry flag temporarily cleared, reverse source rows into calculated output stride, preserve repeated height queries and return the allocation or report allocation failure | `materialize_surface_bits` | `differential-verified` |
| `0x0040A4A2` | Return null for absent bits, materialize scratch bits only for selector-one positive-height or selector-zero nonpositive-height state, and otherwise return the original bits | `prepare_surface_bits` | `differential-verified` |
| `0x0040A4F0` | Release the scratch allocation stored at object offset eight through the native heap free boundary and unconditionally clear that field | `release_surface_scratch` | `differential-verified` |
| `0x00409CAA` | Free the two owner fields only when offset `0x18` is nonzero, clear those markers, release scratch, then delete and clear the three native GDI handles | `destroy_surface_default_destroy_surface_slot_1` | `differential-verified` |
| `0x00409D6E` | Create a halftone palette for a zero entry count, or allocate a `LOGPALETTE` with the heap retry flag suspended, convert native BGRX entries, create/store the palette and release the descriptor | `create_surface_palette` | `differential-verified` |
| `0x00409EEC` | Return `1 << format` for the four supported bitmap depths when the explicit color count is zero; otherwise return its low `16` bits while preserving the surface pointer's high word | `surface_palette_entry_count` | `differential-verified` |
| `0x00409F80` | Return zero above eight-bit display depth; otherwise create a missing surface palette, select it with background realization disabled and return the `RealizePalette` count | `select_surface_palette` | `differential-verified` |
| `0x00409FE8` | Reject missing metadata or bits, resolve negative destination dimensions from surface geometry, select the surface palette, set stretch mode `3` and stretch the zero-origin DIB with raster operation `0x00CC0020` | `stretch_surface_dibits` | `differential-verified` |
| `0x0040A095` | Repair a missing bitmap, resolve negative destination dimensions, select the bitmap into a compatible DC, stretch it with mode `3` and raster operation `0x00CC0020`, then delete the temporary DC | `stretch_surface_bitmap` | `differential-verified` |
| `0x0040A154` | Reject a missing surface header, compare the full display depth with the header's `16`-bit depth, and dispatch to the compatible-DC bitmap stretch or zero-origin DIB stretch | `render_surface` | `differential-verified` |
| `0x0040A1C2` | Create a one-image native list at the queried width and height, repair absent bitmap or mask handles through the native methods, then add, draw and destroy the list only when both handles exist | `render_surface_image_list` | `differential-verified` |
| `0x0040A28B` | Create a one-image native list at the queried geometry, repair a missing bitmap or mask, add both handles, call `ImageList_DrawEx` with zero extents and native colors/flags, then destroy the list | `render_surface_image_list_ex` | `differential-verified` |
| `0x0040A79D` | Compare the object's 72 cached three-byte resource descriptors against runtime entries `0xAE` through `0xF5`, returning one at the first difference and zero when all match | `surface_resource_triplets_differ` | `differential-verified` |
| `0x0040AA39` | Decode direct RGB or an exact `0x01000000` palette-index colour, proportionally scale every entry of an initialized high-depth surface palette, or dispatch to the fixed low-depth bitmap shader when palette entry `0x12` is at least `0x0F` | `shade_surface_palette` | `differential-verified` |
| `0x0040A58A` | Validate eight-bit metadata, calculate packed and source strides, allocate mask storage with retry suspended, pack low-to-high source matches into a one-bit row bitmap, store and return it, then release surface scratch | `initialize_surface_mask` | `differential-verified` |
| `0x004306AA` | Recolour every nonzero indexed pixel through the fixed palette, transparent-reference or direct RGB sum, native `MulDiv`, four-bit channel clamp and 16x16x16 reverse lookup, clearing the selected transparent index only in mode-dependent paths | `shade_palette_bitmap` | `differential-verified` |
| `0x0043087A` | Replace each nonzero indexed pixel with the reverse-palette lookup for the byte-wrapped average of its three RGB components after native division by three | `grayscale_palette_bitmap` | `differential-verified` |
| `0x00430948` | Visit the row-major bitmap and fill cells whose x/y parities match, preserving only nonzero source pixels in fill mode and unconditionally clearing them in clear mode | `checkerboard_fill_bitmap` | `differential-verified` |
| `0x00430A76` | Magnify each indexed source pixel into a 2x2 output block, fuse occupied right/down/corner edges through the fixed palette reverse lookup, then fill transparent-cell corners from occupied diagonal neighbours | `magnify_blend_palette_bitmap` | `differential-verified` |
| `0x004303C0` | Add one common tint to all three RGB components of every nonzero palette index, saturating each at `0x0F` before reverse lookup | `add_tint_palette_bitmap` | `differential-verified` |
| `0x0043053E` | Apply `red, blue, green` component settings per palette index, subtracting a doubled distance below eight and adding a doubled distance above eight with four-bit saturation and reverse lookup | `adjust_palette_bitmap` | `differential-verified` |
| `0x0045C085` | Store the selected session command and enable dialog item one only when the selection is not `0xFF` and the native two-thirds progress threshold is met | `set_session_selection` | `differential-verified` |
| `0x0045C528` | Attach a non-null dialog window and enable item one only when both the progress field is nonzero and its native two-thirds threshold is met | `attach_session_dialog_window` | `differential-verified` |
| `0x0045D275` | Send command one through the native `WM_COMMAND` message target with explicit zero loop and notification fields | `send_session_previous_command` | `differential-verified` |
| `0x0045D299` | Send command two through the native `WM_COMMAND` message target with explicit zero loop and notification fields | `send_session_next_command` | `differential-verified` |
| `0x0045DAA5` | Format the two native session counts into the fixed commander-label buffer and send it to dialog item `0x56C` with message `0x0C` | `update_session_status_text` | `differential-verified` |
| `0x0045DF3C` | Test the supplied point against the two fixed native hover rectangles in order and return the region index or `0xFF` | `session_hover_region` | `differential-verified` |
| `0x0045DFA6` | Capture the native hover window, store a hit region, notify owner `0x004B69B0` and refresh only when the point reaches one of the two regions | `enter_session_hover` | `differential-verified` |
| `0x0045E002` | Resolve the hover region only while the native hover window owns capture and refresh the cached region whenever it changes | `track_session_hover` | `differential-verified` |
| `0x0045D7AF` | Resolve the selected unit record with the native `0x0FFF` word mask, activate that unit and then restore the fixed game window as active | `finalize_session_selection` | `differential-verified` |
| `0x0045D217` | Begin drawing, render every counted session item, select and release native dialog surface seven, restore surface zero and update the commander status text | `render_session_items` | `differential-verified` |
| `0x0045CE20` | Begin drawing, refresh every active session unit in index order, finish drawing and update the commander status text | `refresh_session_units` | `differential-verified` |
| `0x0045CCA0` | Select native surface eight, begin drawing, configure state zero with color `0x1F` and draw the indexed `0x30`-square unit bitmap at the native grid coordinate before restoring surface zero | `draw_session_unit` | `differential-verified` |
| `0x0045CD34` | Draw the indexed `0x30`-square unit bitmap, configure state four and draw its indexed `0x30`-square overlay at the same grid coordinate, then configure state zero and restore surface zero | `draw_session_unit_with_overlay` | `differential-verified` |
| `0x0045CE6D` | Render one session-grid entry from its unit record, including the `0x38` by `0x40` drawable background, `0x30`-square unit or shaded capture, level text and centered non-digit unit name with the native selection palette | `render_session_item` | `differential-verified` |
| `0x0043030E` | Apply the palette blend from `0x0042FD5A`, configure primary surface state and colors to zero, then draw the blended local bitmap at the native rectangle | `render_shaded_bitmap` | `differential-verified` |
| `0x0042FD5A` | Blend indexed mask and source bitmaps through the fixed native palette, including brightness modes, optional mask palette, 32-bit wrapping weights and narrow-before-clamp reverse lookup | `blend_indexed_bitmap` | `differential-verified` |
| `0x0042FB10` | Find the closest palette entry in the inclusive `10..245` search band using absolute channel differences, dominant-channel matching, maximum-first scoring and native tie retention | `nearest_palette_index` | `differential-verified` |
| `0x0042FCC6` | Rebuild all `0x1000` reverse-palette entries in the native red/green/blue nibble order | `rebuild_reverse_palette` | `differential-verified` |
| `0x0041E050` | Load one of the three fixed palette resources, configure surface mode `7`, decode the low 16-bit resource index, narrow palette bytes to high nibbles, rebuild the reverse table and preserve both cleanup calls | `load_palette_resource` | `differential-verified` |
| `0x0040BC1A` | Decode the fixed unit-resource state at `0x004AC640` through `0x0041FC89`, rejecting unsigned indices greater than or equal to `0x73` | `decode_fixed_unit_resource` | `differential-verified` |
| `0x0041C350` | Forward a supplied resource, index and destination to `0x0041FC89` and preserve the decoded-size return value | `decode_lzss_resource` | `differential-verified` |
| `0x0041E6E2` | Decode any supplied index from the fixed UI-resource state at `0x004AC538` through `0x0041FC89` | `decode_fixed_ui_resource` | `differential-verified` |
| `0x0041E1F3` | Configure surface mode `7` and animate palette entries `10..245` from byte offset `0x1E` of the loaded palette block | `animate_loaded_palette` | `differential-verified` |
| `0x0041E1E9` | Forward the loaded-palette animation refresh entry | `refresh_loaded_palette` | `differential-verified` |
| `0x0041E222` | Animate palette entries `10..245` to black through the zero-mode palette transition | `fade_palette_to_black` | `differential-verified` |
| `0x0041E231` | Use a zero mode for immediate black or any nonzero mode for eleven direct integer-scaled fade levels, pumping each message and waiting one tick per level only at 8-bit color depth | `fade_loaded_palette` | `differential-verified` |
| `0x0041E405` | Configure surface mode `7`, fade through levels `0..9`, restore entries `10..245` from the loaded palette, wait three ticks and flush fixed window objects | `restore_loaded_palette` | `differential-verified` |
| `0x0047993A` | Send `WM_COMMAND` `0x111` with wparam one and lparam zero to the secondary action-panel window | `send_action_panel_command` | `differential-verified` |
| `0x0047ADE4` | Reject negative indices; otherwise query the item identity, select its low 12 bits, optionally refresh fixed unit-status object `0x004B4250` in begin/load order, and always activate secondary window `0x004B7508` | `select_action_at_index` | `differential-verified` |
| `0x0047963C` | Resolve controls `0x560`, `0x564` and `0x565` in order and invalidate each with a null update rectangle, null region and `RDW_INVALIDATE` | `redraw_action_panel_controls` | `differential-verified` |
| `0x00479728` | Reject action indices at or above `0x200`; otherwise play the hidden-panel sound, refresh the `0x48`-byte record, redraw controls `0x560`, `0x564` and `0x565`, restore the panel and select surface zero | `refresh_action_panel_redraw_action_panel_with` | `differential-verified` |
| `0x00479795` | In mode three rebuild action identities with selector one and retry selector zero on absence, publish the selected index and refresh the raw indexed table entry | `select_action_identity` | `differential-verified` |
| `0x00479A01` | Process a visible secondary-panel activation, remove selected mode-three kind-three identities, repair the selected index and refresh only a current matching entry | `toggle_action_selection` | `differential-verified` |
| `0x00479954` | Fill all `512` action-list dwords with `0x0000FFFF`, install one identity and terminator, reset selection and refresh the identity | `replace_action_list_with_identity` | `differential-verified` |
| `0x004799B0` | Find an action below `0x200`, replace the list when absent or refresh the selected table entry when present | `ensure_action_index_selected` | `differential-verified` |
| `0x00479B59` | Reset selected action index `0x004B7504`, reuse or create dialog resource `0xA6`, then hide it; null creation returns zero without calling `ShowWindow` | `open_action_dialog` | `differential-verified` |
| `0x00479BBD` | Call `0x00479B59` and run `0x004607FF` only after the dialog open path succeeds, preserving the boolean result | `initialize_action_dialog_main` | `differential-verified` |
| `0x00479BD9` | Hide the secondary action dialog and invoke the fixed session-close sequence `0x0047645E` | `close_action_dialog` | `differential-verified` |
| `0x00479BF1` | Hide popup, auxiliary and secondary windows in order, write `0x0000FFFF` to `0x0048BAE0..E8`, then reset game status | `hide_action_dialog` | `differential-verified` |
| `0x00465392` | Play sound zero through the forced direct-sound wrapper using the fixed native sound state at `0x004B69B0` | `update_fixed_rich_edit_bold` | `differential-verified` |
| `0x00465453` | Map a dword choice in the array at object offset `0x18` through RichEdit message `0x1011` and add the native per-choice bias | `rich_edit_choice_bias` | `differential-verified` |
| `0x0047B2D0` | Initialize the base object and seven dwords at offset `0x18`, then install vtable `0x004876D0` and clear offsets `0x0C` and `0x14` | `initialize_surface_holder` | `differential-verified` |
| `0x0047B350` | Initialize the base object and seven dwords at offset `0x10`, then install vtable `0x004876E0` and clear offset `0x0C` | `initialize_small_surface_holder` | `differential-verified` |
| `0x0047B120` | Destroy the surface at offset `0x18` through `0x0040B890`, then forward the base object to `0x0046279F` | `destroy_surface_holder` | `differential-verified` |
| `0x0047B170` | Destroy the surface at offset `0x10` through `0x0040B890`, then forward the base object to `0x0046279F` | `destroy_small_surface_holder` | `differential-verified` |
| `0x0040BB48` | Copy an action line into the fixed `0x004A1128` buffer, invoke the action text renderer with that exact buffer and dispatch title action mode two | `route_action_text` | `differential-verified` |
| `0x0040BB78` | Copy a notice line into the fixed `0x004B0758` buffer, invoke the notice text renderer with that exact buffer and dispatch title action mode two | `route_notice_text` | `differential-verified` |
| `0x0040BBA8` | Loop on the fixed `0x004ABF9C` transition mask, invoke `0x004180C1` with the fixed scene receiver and a pushed zero whenever the complete state is not two, and preserve the exact `0x6E` exit mask | `wait_for_startup_transition` | `differential-verified` |
| `0x0047B080` | Initialize the base object and embedded surface holders at offsets `0x18`, `0x4C`, `0x80`, `0xB4` and `0xE0`, then install composite vtable `0x00487658` | `initialize_surface_composite` | `differential-verified` |
| `0x0047AFF0` | Destroy embedded surface holders at `0xE0`, `0xB4`, `0x80`, `0x4C` and `0x18` in that order, then destroy the base subobject | `destroy_surface_composite` | `differential-verified` |
| `0x0047B230` | Initialize the base object and embedded surface holders at `0x18`, `0x4C` and `0x80`, then install composite vtable `0x00487668` | `initialize_medium_surface_composite` | `differential-verified` |
| `0x0047B1C0` | Destroy embedded surface holders at `0x80`, `0x4C` and `0x18` in that order, then destroy the base subobject | `destroy_medium_surface_composite` | `differential-verified` |
| `0x004758F8` | Initialize the fixed composite object at `0x004B6A98` through `0x0047B080` | `initialize_fixed_surface_composite` | `differential-verified` |
| `0x00475919` | Destroy the fixed composite object at `0x004B6A98` through `0x0047AFF0` | `destroy_fixed_surface_composite` | `differential-verified` |
| `0x00475937` | Initialize the fixed medium object at `0x004B6BC0` through `0x0047B230` | `initialize_fixed_medium_surface` | `differential-verified` |
| `0x00475958` | Destroy the fixed medium object at `0x004B6BC0` through `0x0047B1C0` | `destroy_fixed_medium_surface` | `differential-verified` |
| `0x004758E9` | Initialize the fixed composite at `0x004B6A98`, then register exit callback `0x00475919` through `0x00475907` | `run_fixed_surface_lifecycle` | `differential-verified` |
| `0x00475928` | Initialize the fixed medium object at `0x004B6BC0`, then register exit callback `0x00475958` through `0x00475946` | `run_fixed_medium_lifecycle` | `differential-verified` |
| `0x00478688` | Refresh one action record's panel controls, unit identity and team, class and level text, action status, surface-four image, five nested panels and identity-controlled final controls | `refresh_action_panel_default_refresh_panel` | `differential-verified` |
| `0x004783C1` | Refresh the selected unit's five action selectors, load its fixed 200-byte description record from `IMSG.E5` by low-12-bit identifier, and emit the configuration-gated deployment and retreat counts at exact GBK widths and control order | `refresh_action_unit_panel` | `differential-verified` |
| `0x00477B62` | Refresh the 53-class identity, nine equipment compatibility slots, five ordered ratings, movement value and fixed class description, then decode or derive the action image, preserve resource close/destroy paths and center both `UNIT_MOV.E5` and `HITAREA.E5` surfaces | `refresh_action_terrain_panel` | `differential-verified` |
| `0x00460863` | Attach the fixed source window to action control `0x434`, center it with native signed wraparound and two-pixel extents, move it to the origin and show it | `complete_action_layout` | `differential-verified` |
| `0x00478A0F` | Build a unit status line from record masks `8`, `2`, `0x10`, `4`, stat bytes `+0x18`, `+0x1A`, `+0x19`, `+0x1B`, `+0x1C`, record bit `+0x0D`, and the exact native GBK text order | `set_action_status_text` | `differential-verified` |
| `0x0041E5C2` | Release fixed window objects before invoking the nonzero palette fade | `release_and_fade_loaded_palette` | `differential-verified` |
| `0x0041E5DB` | Increment the byte render-frame lock counter and issue the renderer update with adjustment zero | `retain_render_frame` | `differential-verified` |
| `0x0041E5F6` | Issue the renderer update with adjustment one only when the frame-lock counter is nonzero, then decrement it | `release_render_frame` | `differential-verified` |
| `0x0041B8AF` | Send `WM_QUERYENDSESSION` with zero wparam/lparam and return true only for an exact result of one | `query_window_session_end` | `differential-verified` |
| `0x0041B8CF` | Send `WM_ENDSESSION` with a normalized zero/one wparam from the full signed ending argument | `set_window_session_end` | `differential-verified` |
| `0x0041C290` | Pass receiver offset `0x0C` to the embedded vtable destructor | `destroy_window_control_subobject` | `differential-verified` |
| `0x0041A466` | Return zero when fixed byte `0x004B6930+0x78` is nonzero; otherwise construct a `0x280`-byte save-dialog object, open mode 1, return one only for signed results 0 through 9, and destroy the embedded object after either result branch | `save_state_dialog` | `differential-verified` |
| `0x0041A347` | Apply the same busy gate and `0x280`-byte dialog object as the save entry, open load-dialog mode 0, return one only for signed results 0 through 9, and destroy the embedded object after either result branch | `load_state_dialog` | `differential-verified` |
| `0x0041A3F9` | Preserve the low byte from `0x0040B913`, open load-state dialog `0x0041A347`, return zero without UI cleanup on cancellation, otherwise call menu update `0x004759BC` with zero and then either the fixed status clear/fade/close sequence for mode 2 or the fixed byte-5 store for mode 3 before returning the dialog result | `finish_load_state` | `differential-verified` |
| `0x00449DE6` | On a nonzero enable flag, perform three separate reads from fixed `0x004B3D08+0x520`, applying the values in order to window border `0x0047BC88` with an unused zero argument, menu state `0x004759BC` and fixed `0x004B5F80+0x04`; on zero, clear all three in the same order | `toggle_status_ui` | `differential-verified` |
| `0x00449D96` | In native mode three, test popup window `0x004B5FD8`; bring the freshly reread handle to the top when visible, otherwise render fixed map object `0x004B3D08`, show the freshly reread handle with command 5 and render the map again | `toggle_popup_window` | `differential-verified` |
| `0x0046838C` | Construct the `0xEA4`-byte nested text-layout object on the stack, invoke `0x004680B2` with the caller instance and parent, and destroy the object after the modal returns | `run_configuration_dialog` | `differential-verified` |
| `0x0041C260` | Initialize the base vtable state at `+0`, initialize the embedded native layout at `+0x0C`, then install vtable `0x00486640` | `initialize_save_dialog_object` | `differential-verified` |
| `0x0041C3C0` | Send zero-argument message `0x1004` to the window held at receiver offset `0x10` and return the unmodified `SendMessageA` result through EAX | `notify_window_control_1004` | `differential-verified` |
| `0x0041C430` | Send message `0x101D` and the unmodified wparam to the window held at receiver offset `0x10` | `notify_window_control_101d` | `differential-verified` |
| `0x0041C4B0` | End the receiver's dialog from offset `0x04` with result `-1` | `close_window_control_dialog` | `differential-verified` |
| `0x00403340` | Forward a timed deadline object and amount through the thiscall deadline-setter wrapper | `set_timing_deadline_default_set_deadline` | `differential-verified` |
| `0x0042C4AC` | Record the current native 50-tick clock as the global elapsed-time epoch | `capture_timing_epoch` | `differential-verified` |
| `0x0042C4BB` | Return the unsigned 50-tick distance from the recorded epoch with native 32-bit wraparound | `elapsed_timing_ticks` | `differential-verified` |
| `0x0042C45F` | Store the current 50-tick clock plus the supplied amount as a timed deadline | `set_timing_deadline_timing_wait` | `differential-verified` |
| `0x0042C479` | Compare the first tick sample to the deadline and sample again only when it is signed-less, then return the unsigned remaining distance | `remaining_timing_ticks` | `differential-verified` |
| `0x0042F7F0` | Return one exactly when the native remaining timing count is zero | `wait_timing_ready` | `differential-verified` |
| `0x0042C4E0` | Pump one window message repeatedly until the native deadline predicate succeeds | `wait_for_timing` | `differential-verified` |
| `0x0042C858` | Store the low 16-bit action value at `0x004B0772` and invoke the mode-two action hook | `set_dialog_action_word` | `differential-verified` |
| `0x0042C8B0` | Render a NUL/line-feed dialog fragment with native byte advancement, interactive interruption and control-code delays | `render_dialog_text` | `differential-verified` |
| `0x004075A7` | Select the native dialog unit-name width from the low 12-bit record identifier, action flags and mode, preserving every special width branch | `dialog_record_width` | `differential-verified` |
| `0x0041E6A3` | Configure the selected primary surface for the requested color and draw an inclusive rectangle from the native coordinate arguments | `fill_dialog_rectangle` | `differential-verified` |
| `0x0041EE53` | Reverse each fixed-width dialog row independently with the native 16-bit row counter and masked source width | `reverse_dialog_rows` | `differential-verified` |
| `0x00473202` | Draw the dialog-window tile grid and style-specific three-pixel border through the native surface and render-frame sequence | `draw_dialog_window_background` | `differential-verified` |
| `0x0047349C` | Prepare a capped dialog-window layer stack with native inset geometry, area accumulation and primary-surface resolution | `prepare_dialog_window` | `differential-verified` |
| `0x004735BB` | Prepare the fixed dialog-window object and draw its background through the native wrapped geometry and style calls | `draw_dialog_window` | `differential-verified` |
| `0x00473623` | Pop the current dialog layer and draw its stored geometry after compositing the remaining lower-layer area | `draw_dialog_window_top_layer` | `differential-verified` |
| `0x004736EC` | Repaint the window special bands, inset edge and zero band in the native call order | `redraw_window_frame` | `differential-verified` |
| `0x00473A30` | Clear the progress thumb and store a new window span only when the width changes | `set_window_span` | `differential-verified` |
| `0x00473A5B` | Redraw a changed progress thumb from the native progress position before repainting the zero band | `refresh_window_thumb` | `differential-verified` |
| `0x00473AE5` | Draw the three nested decorated window bands selected by the low mode byte | `draw_window_tint` | `differential-verified` |
| `0x00473BEF` | Draw the inset highlight rectangle from the stored window span with native signed wraparound | `draw_window_edge` | `differential-verified` |
| `0x0047371D` | Track scrollbar clicks, dragging, page steps and arrow steps with the native region gates and final thumb refresh | `update_scrollbar_pointer` | `differential-verified` |
| `0x00425BC2` | Pump one message and refresh the shared cursor tracker from the active game window | `poll_scrollbar_cursor` | `differential-verified` |
| `0x00425C0D` | Return the shared tracker interaction code for the active game window | `scrollbar_interaction_state` | `differential-verified` |
| `0x00462BDE` | Capture the client area into a retry-suspended heap buffer, initialize and attach the bitmap surface, hide the visibility window, restore selection and free the buffer | `begin_visible_window` | `differential-verified` |
| `0x00462B2C` | Hide the companion for selector zero and, when count and visibility message `0x173` permit it, refresh through `0x172` and size from the surface height then width plus two; show the companion for a zero-count nonzero selector and delegate other selectors to `0x00462BDE` | `activate_window_content` | `differential-verified` |
| `0x00462E1A` | Capture a positive-count client area into retry-suspended heap storage, resize surface `0x18` through `0x0040995F`, publish it through `0x172`, hide the companion, restore selection and release the buffer | `refresh_window_surface` | `differential-verified` |
| `0x00475E67` | For a valid object window, lock updates while activating surfaces `0x18`, `0x4C` and `0x80` plus action windows `0xB4` and `0xE0`, then store the selector at `0x10C` unconditionally | `set_window_content_visible` | `differential-verified` |
| `0x00475FC7` | Require a valid object window and refresh surface `0x18`, `0x4C` or `0x80` for selectors zero, one or two through `0x00462E1A` | `refresh_selected_window_surface` | `differential-verified` |
| `0x00476029` | Render action module `+0xB4` for selector zero and `+0xE0` for every nonzero selector with the supplied mode | `render_action_window` | `differential-verified` |
| `0x00476176` | When the toolbar window is valid, lock updates, activate content modules `+0x18`, `+0x4C` and `+0x80`, then unlock with a null window | `update_title_window_content` | `differential-verified` |
| `0x004761D9` | Construct fixed title object `0x004B6BC0`, publish its window to `0x004B6A8C` and return whether creation succeeded | `construct_title_window_reset_title_window` | `differential-verified` |
| `0x00476203` | Construct fixed session object `0x004B6A98`, publish its window to `0x004B6A8C` and return whether creation succeeded | `construct_session_window_default_construct_session` | `differential-verified` |
| `0x0047645E` | Hide and destroy the active window, reconstruct the title window, send message five, show it and reset menu zero | `reset_title_window` | `differential-verified` |
| `0x004764B8` | Hide the active window, destroy the fixed title action window, reconstruct the session window, send message five, show it and reset menu zero | `reset_session_window` | `differential-verified` |
| `0x00462A32` | Create the text child with class `0x0048E6B4`, title `0x004B6908` and style `0x5000100E` using wrapping width-and-height plus two, then attach it and reparent, resize and activate a valid companion | `create_text_window` | `differential-verified` |
| `0x00462F79` | Load the action bitmap, size the child from the surface width and height, create it with class `0x0048E6BC` and style `0x4000000E`, attach it, select the empty-field or window-DC surface path and apply visibility | `create_action_window` | `differential-verified` |
| `0x00475D21` | Reuse a valid session window or create its toolbar, three measured text modules at `+0x18`, `+0x4C` and `+0x80`, two action modules at `+0xB4` and `+0xE0`, then clear the `+0x10C` selector | `construct_session_window_window_runtime_dependencies` | `differential-verified` |
| `0x00476063` | Reuse a valid title window or create its toolbar, measured text modules at `+0x18`, `+0x4C` and `+0x80`, and store `0x38` only after successful toolbar creation | `construct_title_window_window_runtime_dependencies` | `differential-verified` |
| `0x00462CF4` | On a nonzero visibility message, show and clear the window, resize to the absolute surface dimensions plus two, then destroy the surface unconditionally | `end_visible_window` | `differential-verified` |
| `0x00462D7C` | Run the first-visible initialization only when the main and visibility windows are valid and the activation count is zero, then increment that count | `retain_window_activation` | `differential-verified` |
| `0x00462DC9` | Decrement the activation count, run the exact zero-result cleanup with a valid window and clamp only a negative result to zero | `release_window_activation` | `differential-verified` |
| `0x004623A6` | Center the dialog over a visible, non-iconic anchor or the primary work area, clamp both axes against the work area and move without changing size or Z-order | `center_action_window` | `differential-verified` |
| `0x0046436D` | Create a one-pixel-wide DPI-scaled action image list, attach it through message `0x1003` and release the action-window DC | `initialize_action_image_list` | `differential-verified` |
| `0x0047A3CC` | Initialize mode and selector state, publish all mapped action-column labels and styles, apply conditional control visibility, install the image list and reconcile the final layout | `initialize_action_panel_content` | `differential-verified` |
| `0x0047A64F` | Generate all configured action-list column strings, apply native class/status/record colors, preserve DC text color, advance each row rectangle and draw through the verified shadowed-text path | `render_action_row` | `differential-verified` |
| `0x004643DF` | Hide the horizontal scroll bar, derive the positive-row or full-page vertical delta with native signed division, then resize the control by that delta | `resize_action_panel` | `differential-verified` |
| `0x0046403F` | Send zero-argument message `0x102A` to the action control | `notify_action_panel_changed` | `differential-verified` |
| `0x00463E67` | Increment the unsigned capture-depth counter and release mouse capture only when the action control currently owns it | `begin_action_panel_capture` | `differential-verified` |
| `0x00463F36` | Increment the signed window-update counter and lock painting on the dialog window only on the zero-to-one nesting transition | `begin_action_panel_update` | `differential-verified` |
| `0x00463F67` | Decrement the signed window-update counter, clamp every non-positive result to zero and unlock painting at the zero boundary | `end_action_panel_update` | `differential-verified` |
| `0x00463ECD` | Follow the child-window style chain to the top level, then report the action panel available only when capture depth is zero and the dialog-owner lookup returns null | `action_panel_available` | `differential-verified` |
| `0x00463636` | Forward a child window to the verified native attach routine with the original receiver object | `attach_action_window_child` | `differential-verified` |
| `0x0046364F` | Destroy the child window at object offset `0x08`, ignore the Win32 result, then clear the dialog and control handles | `destroy_action_window_window_runtime_dependencies` | `differential-verified` |
| `0x00463691` | Route size synchronization, left-click action-record probing with sound, command repaint and the fallback vtable call through their exact native branch order | `route_action_window_message` | `differential-verified` |
| `0x00463811` | Route the native rich-edit mouse-message subset through coordinate line selection, sound zero on a left-button hit and vtable `+0x08`/`+0x04` fallback semantics | `dispatch_rich_edit_mouse_message` | `differential-verified` |
| `0x004638F9` | Transform and scan rich-edit line metrics, replace the containing line coordinate with its signed half-height centre and preserve the transformed selectability flag | `select_rich_edit_line` | `differential-verified` |
| `0x004639D7` | Query rich-edit line metrics, force flag bit `0x8000`, clear bit `0x4000` and submit every modified line through message `0x1204` | `format_rich_edit_lines` | `differential-verified` |
| `0x00463A66` | Handle draw-item id `100`, map line style bits to RichEdit flags, paint the frame and draw text with the system highlight color and exact mode-one shadow selector | `draw_rich_edit_control_line` | `differential-verified` |
| `0x0046305A` | Hide the child window with command zero for a zero selector and show it with command five for every nonzero 32-bit selector | `set_action_window_visible` | `differential-verified` |
| `0x00464A97` | Dispatch native action-panel messages, reading the draw HDC from `DRAWITEMSTRUCT+0x18`, sending initialization text to the control handle, and preserving notification, owner-draw, activation and refresh order | `dispatch_action_panel_message` | `differential-verified` |
| `0x00464FEF` | Clear the action-panel window handles, byte `0x14`, item array and capture state, freeing a present array through the native heap wrapper before resetting the previous item to `-1` | `reset_action_panel_state` | `differential-verified` |
| `0x00464E1F` | Toggle the previous item selection, publish the three-word request through message `0x1030`, then store the item or `-1` | `update_action_panel_item` | `differential-verified` |
| `0x00464535` | Re-query the control count before every item probe, stop only when message `0x102C` returns exactly two, query once more and return `-1` when the final WPARAM equals the signed count | `find_action_panel_selected_item` | `differential-verified` |
| `0x00464599` | Choose text and row colors from the exact `0x102C` selected state and vtable `+0x20` value, including odd/even unselected colors, then draw the action row | `draw_action_panel_item` | `differential-verified` |
| `0x00464F8E` | Select the first available action item through the availability and item queries, then send the draw request and invoke vtable offset `0x30` with `0xFFFFFFFF` | `select_action_panel_current_item` | `differential-verified` |
| `0x00465225` | Validate captured control ownership, obtain the current item through vtable offset `0x10`, release capture for negative items, and redraw when the state query is not selected | `validate_action_panel_capture` | `differential-verified` |
| `0x00464E90` | Route action-control pointer events through availability and window ownership, obtain the current item through vtable `+0x10`, issue the `0x102C`/`0x102B` requests, set capture and run the `0x205` cleanup path while preserving the native ineffective 16-bit key guard | `handle_action_panel_pointer` | `differential-verified` |
| `0x004652B9` | Walk child windows to the top-level owner, enter a capture-depth guard, dispatch double-click action/commit and mouse-activate routes, leave the guard and forward inactive messages unchanged | `relay_action_panel_pointer` | `differential-verified` |
| `0x00465053` | Dispatch action-panel size, timer, close, command, pointer and activation messages through their native virtual methods, including the exact close-value range, secondary-object request, focus branch and vtable `+0x04` fallback | `dispatch_action_panel_input` | `differential-verified` |
| `0x004651F7` | Select and realize the shared `0x492E08` palette on the supplied DC with background mode one, then draw the action panel and return one | `paint_action_panel` | `differential-verified` |
| `0x00464994` | Destroy the four fixed `0x10C`-byte action-panel objects at `0x004B6168` in the native reverse order through the verified range-destruction primitive | `destroy_fixed_action_panel_objects` | `differential-verified` |
| `0x00464A44` | Query the child window at the control origin and attach it to the embedded selection object only for non-null children different from the control | `attach_action_child_at_origin` | `differential-verified` |
| `0x0046400E` | Send `0x1004` to the action control and issue `0x1027` only for a non-zero first result, preserving the returned count | `query_action_panel_item_count` | `differential-verified` |
| `0x00464239` | Query the action rectangle, handle fixed-height secondary-window and suppressed-layout branches, and update the cached height only after a non-zero `0x100E` result | `layout_action_panel_rectangle` | `differential-verified` |
| `0x004649AF` | Derive the visible row interval from the client/layout rectangles and item count, select row colors with the native signed absolute-parity rule, and draw each row | `draw_action_panel_rows` | `differential-verified` |
| `0x00463FDA` | Send the native 12-byte `0x100D` item-data request with leading selector one and the supplied value in the final dword, returning the complete raw message result | `find_action_item_by_value` | `differential-verified` |
| `0x00464060` | Find an item by data value, reject the `-1` sentinel, otherwise request `0x1015` with the found index in both parameters, update the control window and return true | `redraw_action_item_by_value` | `differential-verified` |
| `0x00463DFA` | Find an item by data value, reject the `-1` sentinel, otherwise bracket `0x1008` deletion and zero-argument `0x102A` notification with the native window-update scope and return true | `delete_action_item_by_value` | `differential-verified` |
| `0x004644A6` | Read the cursor, require `WindowFromPoint` to resolve to the action control, apply `ScreenToClient`, reject Y below the laid-out top, and send the client point through `0x1012`; the native success path returns an uninitialized stack local | `handle_action_panel_cursor` | `differential-verified` |
| `0x0046308D` | Run first-surface initialization with `GetDC`, `409B08`, `ReleaseDC`, invalidation and update, then increment the surface count | `retain_window_surface` | `differential-verified` |
| `0x00463111` | Decrement the surface count, rebuild the bitmap surface and refresh the window on an exact zero result with a valid window, and clamp only negatives | `release_window_surface` | `differential-verified` |
| `0x00463183` | For a visible window, render the attached surface directly for selector zero; for nonzero selectors, select its native bitmap into a compatible DC and apply the fixed `0x550009`/`0x8800C6`/`0x550009` blend sequence | `render_window_image` | `differential-verified` |
| `0x004632B1` | Handle paint message `0x0F` through `BeginPaint`, attached-surface rendering and `EndPaint`, returning zero; otherwise dispatch the three arguments through vtable method `+0x04` | `handle_window_message` | `differential-verified` |
| `0x0046337D` | Store an optional image list and, only when it is nonzero, query height then width, add two with 32-bit wraparound and resize the object window with flags `6` | `set_window_image_list` | `differential-verified` |
| `0x004633CF` | Store the image, then invalidate the entire window with erase enabled and update it only when an image list exists and the window is visible | `set_window_image` | `differential-verified` |
| `0x0046341D` | Apply the verified image-list geometry selector before the verified image refresh selector in native argument order | `move_window_image` | `differential-verified` |
| `0x00475EFA` | Release three string subobjects and two secondary subobjects at the exact native offsets and in order | `release_transition_object` | `differential-verified` |
| `0x00475F45` | Guard lock and unlock with independent `IsWindow` calls, surround three string deactivations, and finish with two secondary deactivations | `flush_transition_object` | `differential-verified` |
| `0x00476EAB` | Refresh the weapon, armor and auxiliary detail rows from action-record bytes `0x2E`, preserving the `0x56F` gate, missing/present branches, repeated entry/value lookups, gauge redraw/show order, generated detail text and color-object updates | `refresh_action_detail_panel` | `differential-verified` |
| `0x0040CC65` | Decode the native 654-byte serialized unit record into the fixed object layout and return the first byte beyond the input | `decode_serialized_unit_record` | `differential-verified` |
| `0x0040CF6A` | Encode the fixed object layout into the native 654-byte serialized unit record and return the first byte beyond the output | `encode_serialized_unit_record` | `differential-verified` |
| `0x0040C7A9` | Scale the entry condition byte by 300 and apply the native state-band and modifier rules while preserving the `0xFFFF` sentinel | `unit_condition_value` | `differential-verified` |
| `0x0040D51B` | Clear the selected action triplet and derive the native action icon from the referenced entry state and type | `unit_action_icon_main` | `differential-verified` |
| `0x0040DA45` | Increment the mapped key binding or add the referenced condition value with the native `999999` clamp | `adjust_record_key_or_condition` | `differential-verified` |
| `0x0040681A` | Classify condition byte `0x11` using the exact unsigned range and explicit-value precedence of the native function | `action_condition_class` | `differential-verified` |
| `0x0040678E` | Map branch byte `0x14` to its native class and return `0xFF` for every unmapped value | `action_branch_class` | `differential-verified` |
| `0x00407C0E` | Accumulate action score from record triplets, condition classes, effect counts, early-state branches and the final entry with byte wraparound | `action_record_score_default_record_score` | `differential-verified` |
| `0x0040721B` | Add the class-five score to record field `0x1C` with the native signed saturating limit 500 | `action_score_limit_500` | `differential-verified` |
| `0x0040724A` | Add the class-six score to record byte `0x20` with the native signed saturating limit 250 | `action_score_limit_250` | `differential-verified` |
| `0x0040C537` | Parse the fixed record header, clear byte `0x10`, reorder the remaining fields and return the first byte beyond the `0x19`-byte source header | `parse_record_header` | `differential-verified` |
| `0x0040C674` | Apply the native count-masked, state-band-dependent saturating byte progression to fields `0x15` and `0x17` | `scaled_state_value` | `differential-verified` |
| `0x0040C812` | Select a state byte according to the native band and subtract `0x12` | `state_value_minus_18` | `differential-verified` |
| `0x0040CB81` | Initialize the action record, 200 action triplets, 17 key bindings and two 20-byte sentinel blocks | `initialize_action_record` | `differential-verified` |
| `0x00463E95` | Decrement the signed object counter, clamp it to zero and dispatch vtable offset `0x40` at non-positive values | `decrement_and_dispatch` | `differential-verified` |
| `0x00464D2B` | Store the value or `-1` according to the selector and dispatch the original value through vtable offset `0x3C` | `store_and_dispatch` | `differential-verified` |
| `0x004261DD` | Refresh and return the client cursor point for the active game window or return the saved inactive-window point | `cursor_position` | `differential-verified` |
| `0x004680B2` | Open configuration dialog resource `0x145` with procedure `0x46D00B`, storing the parent and passing `this` as LPARAM | `open_configuration_dialog` | `differential-verified` |
| `0x0046A9CD` | Open dialog resource `0x147` with procedure `0x46CE1C`, storing the parent and passing `this` as LPARAM | `open_alternative_dialog` | `differential-verified` |
| `0x00479F5F` | Store the parent at offset `0x50` and open dialog resource `0xBA` with procedure `0x47AE9C`, passing `this` as LPARAM | `open_dialog_default_open_dialog_panel` | `differential-verified` |
| `0x0046B799` | Store the parent at offset `0x04` and open dialog resource `0x149` with procedure `0x46CEA9`, passing `this` as LPARAM | `open_dialog_default_open_high_mode_dialog` | `differential-verified` |
| `0x0046C030` | Store the parent at offset `0x04` and open dialog resource `0x148` with procedure `0x46CF36`, passing `this` as LPARAM | `open_dialog_default_open_primary_dialog` | `differential-verified` |
| `0x0046D098` | Open the low 16 bits of the dynamic resource through `DialogBoxParamA` with the global application instance, supplied parent, procedure `0x46D0F8` and `this` as LPARAM, preserving the complete return value | `open_dynamic_dialog` | `differential-verified` |
| `0x0046D0C8` | Create the low 16 bits of the dynamic resource through `CreateDialogParamA` with the global application instance, supplied parent, procedure `0x46D0F8` and `this` as LPARAM, preserving the complete return value | `create_dynamic_dialog` | `differential-verified` |
| `0x0041BF43` | Open the fixed `KANKYOU` template at `0x48B600` through `DialogBoxParamA` with the global instance and parent, procedure `0x41BADD`, null LPARAM and the complete return value | `open_kankyou_dialog` | `differential-verified` |
| `0x0041BF67` | Run the start-dialog loop and dispatch selections zero through three, retry on the default path while the status remains `0xFF`, then perform the selection-error cleanup or successful reset and end-marker path | `run_start_dialog_flow` | `differential-verified` |
| `0x0045E6B3` | Allocate and initialize the `0x214`-byte session, show the native allocation error or open dialog `0xEC`, resolve 15 command bytes into the 31-word return table and destroy the session with flag 1 | `run_game_session_dialog` | `differential-verified` |
| `0x0045BE6D` | Initialize the four buffer holders and eight render blocks, write the six session sentinel fields and allocate the four global-memory buffers in native order while reporting every failed allocation | `construct_game_session` | `differential-verified` |
| `0x004613F3` | Initialize a render block's first three words and write its count, stride, foreground color, zero field and background color through offset `0x1F` | `initialize_render_block_default_initialize_block` | `differential-verified` |
| `0x0045C01B` | Release the four global-memory image holders at offsets `0x38`, `0x4C`, `0x60` and `0x74` in native order | `clear_command_images` | `differential-verified` |
| `0x0045F680` | Clear the four command-image holders and free the session object only when flag bit zero is set, returning the original object | `destroy_game_session` | `differential-verified` |
| `0x00406947` | Resolve a unit action icon from its low 12-bit action index and fall back to the exact 53-entry type table or `0x45` | `unit_action_icon_default_action_icon` | `differential-verified` |
| `0x0043FC48` | Select the action record by the receiver's first dword, resolve its icon, then apply the native low-icon or high-icon image-index adjustment with a byte return | `record_action_icon` | `differential-verified` |
| `0x00430480` | Subtract the native shade from every nonzero indexed pixel and remap it through the 4096-byte RGB table | `tint_session_image` | `differential-verified` |
| `0x0045C119` | Load and optionally tint movement images, initialize the session ordering tables, action markers and the 512-entry unit-word table | `initialize_session_images` | `differential-verified` |
| `0x0045D350` | Map a selected session item to its seven-column grid X coordinate with native unsigned modulo semantics | `session_item_column` | `differential-verified` |
| `0x0045D37A` | Map a selected session item to its seven-column grid Y coordinate with native unsigned division semantics | `session_item_row` | `differential-verified` |
| `0x0045D3A2` | Map a selected drawable session entry to its seven-column grid X coordinate | `session_drawable_column` | `differential-verified` |
| `0x0045D3CC` | Map a selected drawable session entry to its seven-column grid Y coordinate | `session_drawable_row` | `differential-verified` |
| `0x0045BDC3` | Run the native stable insertion sort with byte-only comparator arguments, direction-selected swap predicate and preserved context | `sort_session_bytes` | `differential-verified` |
| `0x0045DE9C` | Dispatch modes zero through five to their fixed comparators and sort the byte array at object offset `0x0A` through the native count and context fields | `order_session` | `differential-verified` |
| `0x0045DCEE` | Compare mode-zero records by their offset-zero word and return the native left-minus-right result | `compare_session_mode0` | `differential-verified` |
| `0x0045DD32` | Compare mode-one records by the categorized rank and return right minus left | `compare_session_mode1` | `differential-verified` |
| `0x0045DD81` | Compare mode-two records by byte `0x2C` and return right minus left | `compare_session_mode2` | `differential-verified` |
| `0x0045DDD0` | Compare mode-three records through the class-zero action stat and return right minus left | `compare_session_mode3` | `differential-verified` |
| `0x0045DE14` | Compare mode-four records through the class-two action stat and return right minus left | `compare_session_mode4` | `differential-verified` |
| `0x0045DE58` | Compare mode-five records through the class-one action stat and return right minus left | `compare_session_mode5` | `differential-verified` |
| `0x00407872` | Map the categorized state through the fixed 27-entry rank table and add the low-state remainder with byte wraparound | `action_rank` | `differential-verified` |
| `0x0045F7D0` | Read active ordering mode `0x0048E3A8` and forward the session object to the fixed comparator dispatcher | `refresh_session_order` | `differential-verified` |
| `0x00406A75` | Read action-record byte `0x2B` and map each supported action index through the native remainder and fixed-icon rules, returning `0xFF` outside the 512-record range or for unmapped indices | `action_icon_code` | `differential-verified` |
| `0x004032D0` | Forward the owned handle record through the native release path while preserving its return value | `destroy_action_record` | `differential-verified` |
| `0x00418F49` | Forward the owned handle record through the native close path while preserving its return value | `release_owned_handle` | `differential-verified` |
| `0x004192C5` | Return success without calling `CloseHandle` for a null handle, preserve the handle on close failure, and clear it exactly after successful closure | `close_owned_handle` | `differential-verified` |
| `0x0047C74E` | Tail-dispatch `DdeClientTransaction` with all eight stdcall arguments and preserve its return value | `dde_client_transaction` | `differential-verified` |
| `0x0044005D` | Return one exactly for action classes 2, 4 and 5 and zero for every other low-byte class | `source_class_gate` | `differential-verified` |
| `0x0043B50D` | Resolve the swapped source and target units, apply the source-class and target-marker gate, target mask, strength bands and source/target modifiers without reading the unused action argument | `relation_probability` | `differential-verified` |
| `0x0043B4B0` | Select the relationship probability only for low-byte mode one or the general action score otherwise, then pass that exact threshold to the native strict random check | `action_probability` | `differential-verified` |
| `0x0043BC4B` | Resolve the target unit from its action record, combine chance-scaled attack and defense bands, apply source-class and target-class multipliers, marker `0x3D` and source-selected marker `0x2D`, optional probability and jitter, then repeat the target-capacity read when clamping | `combat_score` | `differential-verified` |
| `0x0047C0E9` | Hide the auxiliary window and show the secondary window while sending the native close command to the popup window when each is visible | `hide_auxiliary_windows` | `differential-verified` |
| `0x0047257E` | Invalidate and update the supplied window, then repeat in order for fixed windows `0x004B6014`, `0x004B6018` and `0x004B5FDC` only when it is the game window | `repaint_window_default_refresh_window` | `differential-verified` |
| `0x0047252B` | Reparent fixed child window `0x004B6020` to the caller, select surface `0x15` and mode `7`, plot pixel `(0,0)`, reparent the child to the game window and select surface zero | `reparent_child_window` | `differential-verified` |
| `0x0047C156` | Test the converted cursor against the main window and visible popup or secondary window using inclusive native rectangle bounds | `cursor_inside_game_windows` | `differential-verified` |
| `0x0047E698` | Normalize a character to its low 16-bit high-byte and low-byte pair and dispatch it to the glyph bitmap builder | `dispatch_double_byte_glyph` | `differential-verified` |
| `0x0047E6B9` | Render a two-byte glyph through the native main DC, extract its 16-row mono bitmap and copy the metric-selected words into the caller buffer | `build_double_byte_glyph` | `differential-verified` |
| `0x0047E79B` | Render a single-byte glyph through the native main DC, extract its 16-row mono bitmap and copy the metric-selected bytes into the caller buffer | `build_single_byte_glyph` | `differential-verified` |
| `0x0047C883` | Merge a non-empty rectangle into the selected surface's dirty extent, or dispatch the direct copy path when update mode is zero | `add_surface_dirty_rectangle` | `differential-verified` |
| `0x0047C966` | Clamp and copy a source surface rectangle, including the legacy palette-to-DIB channel swap | `blend_surface_rectangle` | `differential-verified` |
| `0x0047CAE3` | Select an in-range surface and load its bitmap-bits pointer into draw base `0x4BA21C` | `select_surface_draw_base` | `differential-verified` |
| `0x0047C754` | Rebuild the active palette, synchronize legacy DIB color tables and invalidate the selected window only when `RealizePalette` reports changes | `rebuild_surface_palette` | `differential-verified` |
| `0x0047CD4F` | Initialize the native 256-entry color cube, rebuild its reserved-entry palette and normalize the realized palette into the packed RGB block | `initialize_surface_palette` | `differential-verified` |
| `0x0047CA88` | Register a native surface slot, resize the selected surface and its window, then advance the surface count | `register_renderer_surface` | `differential-verified` |
| `0x0047CB16` | Rebuild every native surface, install retained bitmaps and palettes, then create the main compatible DC, one-bit DIB, font and text metrics | `rebuild_renderer_surfaces` | `differential-verified` |
| `0x0047CF49` | Initialize the complete surface arrays, clear input and draw state, refresh every surface and show the first native window | `initialize_renderer_surfaces` | `differential-verified` |
| `0x0047D107` | Release each native surface, clear its handle and delete the main DC, retained GDI objects and palette | `destroy_renderer_surfaces` | `differential-verified` |
| `0x0047D340` | Fill the selected surface and merge its full width/height rectangle into the dirty extent | `refresh_surface_rectangle` | `differential-verified` |
| `0x0047EF1F` | Restore a surface's retained GDI object, delete its bitmap and then delete the surface DC | `release_surface` | `differential-verified` |
| `0x0047EC2B` | Read the work area or screen fallback and subtract the native caption and resize-frame metrics from the usable height | `query_work_area` | `differential-verified` |
| `0x0047EC82` | Resize the selected native window until the requested client size is reached, then center or clamp it and move the outer window | `resize_game_window` | `differential-verified` |
| `0x0047EE0D` | Write the selected surface dimensions, skip teardown for width `-1`, rebuild initialized surfaces and restore the selected draw base after success | `resize_selected_surface` | `differential-verified` |
| `0x0047EE63` | Create a renderer DIB surface, record vertical orientation and width delta, then retain its DC, bitmap and prior object | `create_renderer_surface` | `differential-verified` |
| `0x0047F445` | Build a system-reserved logical palette from the selected palette range and preserve the `CreatePalette` return handle | `allocate_system_palette` | `differential-verified` |
| `0x0047F56C` | Select and realize an all-black reserved-entry palette, restore the previous palette and delete the restored object | `rebuild_black_reserved_palette` | `differential-verified` |
| `0x00484ED0` | Tail-dispatch `RtlUnwind` with all four stdcall arguments | `rtl_unwind` | `differential-verified` |
| `0x00482430` | Match the native MSVC C++ exception code, parameter count, magic and zero type-information slot | `is_cpp_exception_record` | `differential-verified` |
| `0x00482770` | Read the registered abort callback slot once, call it when non-null, then call the recovered CRT abort entry and preserve the complete 32-bit EAX result | `abort_main_runtime` | `differential-verified` |
| `0x0048286E` | Call `0x00482770` through the native call/return thunk and preserve its complete 32-bit EAX result | `abort_via_main` | `differential-verified` |
| `0x00449F91` | Initialize the temporary exception-scoped resource, read one random byte and the previous weather value, honor low-byte requests below six directly, otherwise move one step toward the random byte before mapping zero to five and seven to zero, skip all rendering when the weather value is unchanged, and on change cancel timer 999, resolve the fixed four-entry palette, load and present the centred `MEFF.E5` scene, restore surface zero, refresh `WEATHER.E5`, restart timer 999 at 500 ms and destroy the temporary resource | `update_weather_selection` | `differential-verified` |
| `0x004805A0` | Query `GetCurrentDirectoryA` with capacity `0x100` and an otherwise uninitialized stack buffer, ignore the Win32 result, lowercase the first directory byte with OR `0x20`, then subtract `0x60` using 32-bit wrapping without sign extension | `current_drive_from_directory` | `differential-verified` |
| `0x00480538` | Run the empty finalize entry, exchange the modeled renderer handoff value, acknowledge bit 4, refresh and conditionally release surfaces for bit 8, then terminate with the first stack argument | `finalize_renderer_state` | `differential-verified` |
| `0x004806BD` | Read native global dword `0x0048ECF4`, forward all five drawing arguments unchanged to `0x0047E382` only when it is nonzero, and release the five stdcall arguments on both paths | `guarded_masked_draw` | `differential-verified` |
| `0x00482230` | Dereference the exception pointer argument once, call `0x00482770` only when the resulting record's first dword equals `0xE06D7363`, and return zero on every path | `dispatch_exception_or_abort` | `differential-verified` |
| `0x004827DE` | Call `0x00483E80` and preserve its complete 32-bit EAX result if the normally non-returning target is replaced by a returning hook | `abort_via_run` | `differential-verified` |
| `0x00483E80` | Report runtime-error category `0x0A`, dispatch signal `0x16`, then exit with status 3; preserve the final EAX result when a returning test hook replaces the non-returning path | `abort_crt_runtime` | `differential-verified` |
| `0x00421879` | Render fixed event scene `0x00492788` with the two supplied signed centre coordinates, set a four-tick deadline on fixed timing object `0x004B1B18`, then pump the timing/message path once while ignoring the thiscall receiver | `present_scene_event` | `differential-verified` |
| `0x004698AF` | Construct the exact eight-byte overview message `FF 00 00 01 00 00 00 00`, forward it to `0x00468EBE` with the original receiver and preserve the complete 32-bit EAX result | `send_overview_message` | `differential-verified` |
| `0x00480F9A` | Compare the current exception registration with its nested registration and report whether the `0x480F10` chain saved state matches | `detect_abnormal_termination` | `differential-verified` |
| `0x0047EB97` | Call `GetTickCount` and return its unsigned quotient after division by 50 | `tick_count_divided_by_50` | `differential-verified` |
| `0x0047F402` | Forward the four `SetDIBColorTable` arguments and preserve its return value | `set_dib_color_table` | `differential-verified` |
| `0x0047F3CC` | Forward the first three `CreateDIBSection` arguments while padding usage, section and offset with zero | `create_dib_section` | `differential-verified` |
| `0x0047F3E6` | Query a 24-byte `BITMAP` into the caller buffer through `GetObjectA` and return the `bmBits` pointer at offset 20 | `get_object_bits` | `differential-verified` |
| `0x0047F41B` | Forward eight `BitBlt` arguments, append `SRCCOPY` and preserve the native result | `bitblt_copy` | `differential-verified` |
| `0x0047F33E` | Create a screen-compatible DC, set stretch mode three and release the screen DC | `create_compatible_device_context` | `differential-verified` |
| `0x0047F36E` | Initialize the native `BITMAPINFO` after querying the screen bit depth and return one | `initialize_bitmap_info` | `differential-verified` |
| `0x0047F975` | Allocate and lock a global-memory holder under the native state and mode gates | `allocate_memory_holder` | `differential-verified` |
| `0x0047F9B6` | Release an allocated holder, dispatch state two and clear the state byte | `release_memory_holder` | `differential-verified` |
| `0x0040B17F` | Destroy the image list stored at holder offset zero when present and preserve the native `EAX` result | `destroy_image_list_default_destroy_image_list` | `differential-verified` |
| `0x0040B38B` | Request an image-list icon using the supplied index and flags and discard the returned handle | `image_list_get_icon` | `differential-verified` |
| `0x0040B518` | Delete the GDI object at holder offset zero and clear the holder when present | `delete_palette_object_default_delete_palette_slot_1` | `differential-verified` |
| `0x0040B3AC` | Delete an existing palette, temporarily disable heap retry, allocate and fill a `0x404`-byte `LOGPALETTE` through the native eight-bit or fixed-palette branch, create the GDI palette, free the temporary block and preserve allocation or creation failure | `prepare_palette` | `differential-verified` |
| `0x0040B540` | Ensure a holder palette exists, then select the still-non-null palette into the device context with the original foreground flag and realize the device palette | `select_holder_palette` | `differential-verified` |
| `0x0040B75F` | Draw the holder's indexed image-list icon at the supplied device coordinates with flags zero | `image_list_draw` | `differential-verified` |
| `0x0040B78D` | Query an image list's icon size and return its width, or zero when the query fails | `image_list_width` | `differential-verified` |
| `0x0040B7BC` | Query an image list's icon size and return its height, or zero when the query fails | `image_list_height` | `differential-verified` |
| `0x0040B7EB` | Query both image-list icon dimensions into the two caller pointers | `image_list_size` | `differential-verified` |
| `0x0040B80C` | Get the stored image-list icon using the index at holder offset four and flags zero | `image_list_icon` | `differential-verified` |
| `0x0040B8E0` | Forward the holder to the GDI-object deletion helper | `delete_palette_object_default_delete_palette_slot_2` | `differential-verified` |
| `0x00483E20` | Invert `IsBadReadPtr` into the native readable-pointer boolean | `is_readable` | `differential-verified` |
| `0x00483E40` | Invert `IsBadWritePtr` into the native writable-pointer boolean | `is_writable` | `differential-verified` |
| `0x00483E60` | Invert `IsBadCodePtr` into the native executable-pointer boolean | `is_executable` | `differential-verified` |
| `0x004744FB` | Call `CDAudioPause` using the device at holder offset four and preserve its result | `cd_audio_pause` | `differential-verified` |
| `0x00474516` | Call `CDAudioResume` using the device at holder offset four and preserve its result | `cd_audio_resume` | `differential-verified` |
| `0x00474531` | Call `CDAudioIsPlaying` using the device at holder offset four and preserve its result | `cd_audio_is_playing` | `differential-verified` |
| `0x00474596` | Call `CDAudioGetNumTracks` using the device at holder offset four and preserve its result | `cd_audio_get_num_tracks` | `differential-verified` |
| `0x0040EB54` | Wrap the text-layout X coordinate into the inclusive horizontal range | `move_text_x` | `differential-verified` |
| `0x0040EB97` | Clamp the unsigned text-layout Y coordinate to the bottom bound | `move_text_y` | `differential-verified` |
| `0x0040EBD7` | Move the text-layout cursor to X then Y | `move_text_to` | `differential-verified` |
| `0x0040EBFC` | Wrap the saved start-of-line X coordinate | `move_text_line_start_x` | `differential-verified` |
| `0x0040EC3F` | Commit the line start and conditionally advance Y | `advance_text_line` | `differential-verified` |
| `0x0040ECF4` | Store the shadow palette index | `set_text_shadow_index` | `differential-verified` |
| `0x0040ED0A` | Store the shadow-enable flag | `set_text_shadow_enabled` | `differential-verified` |
| `0x0040ED20` | Store the glyph render mode | `set_text_render_mode` | `differential-verified` |
| `0x0040ED6D` | Store a checked and truncated line height | `set_text_line_height` | `differential-verified` |
| `0x0040ED8C` | Store the checked text right limit | `set_text_right_limit` | `differential-verified` |
| `0x0040EDAB` | Reset the text right limit to `0x9F` | `reset_text_right_limit` | `differential-verified` |
| `0x0047F677` | AND source pixels into a strided destination | `and_pixels` | `differential-verified` |
| `0x0047F6B7` | OR source pixels into a strided destination | `or_pixels` | `differential-verified` |
| `0x0047F6F7` | XOR source pixels using the native mode-7 mask rule | `xor_pixels` | `differential-verified` |
| `0x0047F740` | Copy nonzero source pixels using the native mode-7 mask rule | `copy_nonzero_pixels` | `differential-verified` |
| `0x0047F7C2` | Expand packed bits to paired foreground and background bytes | `expand_bits_pair` | `differential-verified` |
| `0x0047F83B` | Expand packed set bits while retaining other destination bytes | `expand_bits_single` | `differential-verified` |
| `0x0047F8AC` | Pack low nibbles into bytes and emit the high-nibble tail | `pack_nibbles` | `differential-verified` |
| `0x0047F210` | Truncate the argument byte and enqueue it as a word | `enqueue_input_byte` | `differential-verified` |
| `0x0047F220` | Enqueue a word into the 16-entry input ring below capacity | `enqueue_input_word` | `differential-verified` |
| `0x0047F24B` | Translate directional and numeric key codes into input words | `translate_key_to_input` | `differential-verified` |
| `0x0047EA6A` | Pump one pending window message and report whether the native input ring currently contains an entry | `pump_and_check_input` | `differential-verified` |
| `0x0047EA7B` | Pump until input is available, return the front word and zero source field, then decrement and wrap the read index | `wait_for_input` | `differential-verified` |
| `0x0047EAC4` | Remove one window message and forward it through translate and dispatch only when `PeekMessage` reports a message | `pump_window_message` | `differential-verified` |
| `0x0047EAF5` | Drain queued input for operation one or drain window messages for operation two while tracking left and right mouse-button state | `process_renderer_input` | `differential-verified` |
| `0x0047F5F9` | Fill an image with zero or `0x10` according to mode | `fill_image` | `differential-verified` |
| `0x0047F61D` | Fill a fixed number of strided rows | `fill_rows` | `differential-verified` |
| `0x0047F649` | Copy strided rows using destination-then-source order | `copy_rows` | `differential-verified` |
| `0x0047F794` | Copy strided rows using reversed stride arguments | `copy_rows_swapped_stride` | `differential-verified` |
| `0x0047EF5F` | Dispatch native window messages for sizing, painting, palette realization, activation, closure, keyboard input and mouse-button state | `window_proc_game_window_proc` | `differential-verified` |
| `0x0047F304` | On the first termination request clear the window callback, mark shutdown started, store the exit code, destroy the main window and exit the process | `terminate_renderer` | `differential-verified` |
| `0x0047B410` | Snap the native surface origin to the 0x30-pixel grid with signed truncating division and write the recovered 15-entry layout object | `constrain_window_layout` | `differential-verified` |
| `0x0047B4F7` | Restore iconic and zoomed windows, clamp the client size, apply the native style mask, adjust and resize the window, then reset the surface clip and title | `reset_window_layout` | `differential-verified` |
| `0x0047B739` | Store the requested window origin as the native layout width and height fields at offsets `0x2C` and `0x30` | `set_window_layout_origin` | `differential-verified` |
| `0x0047B75A` | Clamp the native client size to the work area and `0x500` by `0x400` limits, align it to the `0x30`-pixel grid, adjust the outer frame and return its centered work-area rectangle | `window_frame_bounds` | `differential-verified` |
| `0x0047BAC7` | Derive the auxiliary `0x270`-wide outer frame height from the primary-display metric, grid alignment and native `AdjustWindowRect` behavior | `auxiliary_frame_bounds` | `differential-verified` |
| `0x0047BB9F` | Restore the auxiliary frame position, notify the size window with the inner height, then restore the native title and repaint the game window | `restore_window_frame` | `differential-verified` |
| `0x0047BC6B` | Show the main game window in maximized mode | `maximize_game_window` | `differential-verified` |
| `0x0047BC88` | Toggle the native bordered and thick-frame style bits, capture the non-iconic window rectangle, then restore the title and repaint | `set_game_window_border` | `differential-verified` |
| `0x0047BD6E` | Copy the native layout width and height from offsets `0x14` and `0x18` to offsets `0x1C` and `0x20` | `preserve_window_layout_extents` | `differential-verified` |
| `0x0047BDE5` | Choose direct client placement or centered framed placement and populate all ten native placement fields | `choose_window_placement` | `differential-verified` |
| `0x0047BF83` | Forward message five to the active sizing window, refresh map state and apply the native 16-bit client dimensions, horizontal and vertical bounds, signed grid division, camera move, invalidate and update order when the layout object is present | `handle_window_size_message` | `differential-verified` |
| `0x00453B13` | Refresh the complete map region from signed pixel origins at offsets `0x14` and `0x18`, passing the full truncating signed division results to `0x0045218F` | `refresh_map_region_default_refresh_map` | `differential-verified` |
| `0x00453B48` | Forward byte-sized map origin and extent values to the shared `0x0045218F` renderer while preserving the native undefined high register bytes | `refresh_map_subregion` | `differential-verified` |
| `0x00453E32` | When the state flag at offset `0x50` is nonzero, retain the frame, clear that flag, refresh bytes `0x44` through `0x47` and release the frame in native order | `refresh_map_state` | `differential-verified` |
| `0x0045A0CE` | Clamp the four fixed-region byte coordinates to the map dimensions, reject inverted regions, derive the centered fixed-map origin with the native odd-rounded half difference, subtract signed camera cells from each edge, then run three checkerboard/render/step paths with two ten-tick waits per iteration and clear checkerboard byte `+0x6C` between renders | `center_fixed_map_region` | `differential-verified` |
| `0x0047FB13` | Return zero for a limit below two or apply unsigned PRNG modulo | `random_modulo` | `differential-verified` |
| `0x0047FB32` | Compare the PRNG value modulo 100 with a threshold | `random_less_than` | `differential-verified` |
| `0x0047FBF4` | Format an unsigned value into uppercase radix digits | `format_radix` | `differential-verified` |
| `0x0047FBC3` | Format a signed value with a decimal sign | `format_signed_radix_main` | `differential-verified` |
| `0x0047FCA0` | Append a NUL-terminated source string | `append_zero_string_append` | `differential-verified` |
| `0x0047FCFD` | Copy bytes through the native move helper order | `copy_bytes` | `differential-verified` |
| `0x0047FD40` | Scan and normalize textual option flags | `scan_option_flags` | `differential-verified` |
| `0x0047FDA3` | Scan a decimal integer or asterisk sentinel | `scan_decimal_or_star` | `differential-verified` |
| `0x0047FDE2` | Scan an optional decimal fraction after a dot | `scan_optional_dot_decimal` | `differential-verified` |
| `0x0047FDFF` | Consume a recognized numeric suffix | `scan_single_suffix` | `differential-verified` |
| `0x0047FEB5` | Repeat one character through the output callback and return the original count | `repeat_character` | `differential-verified` |
| `0x0047FE3C` | Emit zero padding followed by a string and return the total width | `write_padded_string` | `differential-verified` |
| `0x0047FE77` | Emit an optional sign prefix and formatted leading digit | `write_sign_prefix` | `differential-verified` |
| `0x0047FEE2` | Format an integer field with native width, precision, sign and alignment rules | `format_number` | `differential-verified` |
| `0x0047C2AA` | Create a suspended native thread and store its handle, ID, priority and running state | `create_thread_object` | `differential-verified` |
| `0x0047C2FF` | Apply the stored thread priority through the native fatal-shutdown failure path | `set_thread_priority` | `differential-verified` |
| `0x0047C32A` | Test the native `0x103` worker exit code or report stopped when the handle is absent | `thread_is_running` | `differential-verified` |
| `0x0047C368` | Suspend a running worker and clear its stored running state | `suspend_thread_object` | `differential-verified` |
| `0x0047C39A` | Resume a suspended worker and set its stored running state | `resume_thread_object` | `differential-verified` |
| `0x0047C3CC` | Exit the worker on the stop flag or pump until the wait value clears | `finish_or_wait_thread` | `differential-verified` |
| `0x0047C434` | Terminate and clear a stored worker handle and running state | `terminate_thread_object` | `differential-verified` |
| `0x0047C468` | Request stop and terminate or pump until the worker clears its handle | `wait_and_terminate_thread` | `differential-verified` |
| `0x0047C4A5` | Store the wait value and pump until the completion flag is set | `set_thread_wait_value` | `differential-verified` |
| `0x0047C4DA` | Initialize the vector base and tail fields while preserving the thread ID | `initialize_thread_vector` | `differential-verified` |
| `0x0047C521` | Forward the worker-running query through the native wrapper | `thread_is_running_wrapper` | `differential-verified` |
| `0x0047C5B4` | Wait for an existing worker, store the data fields and start the fixed file worker | `start_thread_after_exit` | `differential-verified` |
| `0x0047C608` | Initialize the global thread vector and register its cleanup task | `initialize_thread_manager` | `differential-verified` |
| `0x0047C617` | Initialize the hard-coded global thread vector | `initialize_thread_global` | `differential-verified` |
| `0x0047C626` | Register the fixed cleanup callback through the vector append helper | `append_thread_cleanup` | `differential-verified` |
| `0x0047C647` | Convert the native data-file worker result to zero or minus one | `thread_file_entry` | `differential-verified` |
| `0x0047C66B` | Load the fixed `0x384000`-byte global thread data block with unconditional handle cleanup | `load_thread_file` | `differential-verified` |
| `0x0047C534` | Read the first thread-vector field at object offset 0x18 | `field_u32_invoke_slot_6` | `differential-verified` |
| `0x0047C545` | Read the second thread-vector field at object offset 0x1C | `field_u32_invoke_slot_7` | `differential-verified` |
| `0x0047C556` | Read the third thread-vector field at object offset 0x20 | `field_u32_invoke_slot_8` | `differential-verified` |
| `0x0047C567` | Store the first thread-vector field at object offset 0x18 | `store_u32_start_thread_after_exit_slot_1` | `differential-verified` |
| `0x0047C57D` | Store the second thread-vector field at object offset 0x1C | `store_u32_invoke_slot_2` | `differential-verified` |
| `0x0047C593` | Store the third thread-vector field at object offset 0x20 | `store_u32_start_thread_after_exit_slot_2` | `differential-verified` |
| `0x0047C5A9` | Preserve the native no-op member entry without mutating the thread object | `empty_thiscall_load_thread_file` | `differential-verified` |
| `0x00480061` | Format and truncate a string field with native width and alignment rules | `write_string_field` | `differential-verified` |
| `0x00480138` | Dispatch native `%` message formatting to numeric and string field helpers | `format_message` | `differential-verified` |
| `0x00480422` | Format C ABI dword arguments into a caller buffer through the native formatter, advance the global write cursor and append a zero byte | `format_into_buffer` | `differential-verified` |
| `0x0047130C` | Set transparent text background, preserve and restore the DC color, and draw an optional one-pixel-offset shadow followed by foreground text through `DrawTextExA` | `draw_native_text` | `differential-verified` |
| `0x00464D62` | Select the special-window or ordinary text shadow through the native global mode and virtual row query, then draw an action-list row with native count `-1` semantics | `draw_action_text` | `differential-verified` |
| `0x004819E0` | Move overlapping bytes and return the destination | `move_bytes_copy_bytes` | `differential-verified` |
| `0x00481720` | Invoke each non-null function pointer in the unsigned half-open callback range | `invoke_startup_callback_range` | `differential-verified` |
| `0x00481600` | Invoke the optional startup callback followed by the native initializer tables | `invoke_startup_initializers` | `differential-verified` |
| `0x00481750` | Compare zero-terminated byte strings case-insensitively with the native ASCII and locale modes | `compare_case_insensitive` | `differential-verified` |
| `0x00475750` | Initialize the 0x475810 layout object and install the 0x487488 vtable | `initialize_layout_object_construct_text_layout_pair_slot_1` | `differential-verified` |
| `0x00475770` | Initialize the 0x475810 layout object and install the 0x4874E8 vtable | `initialize_layout_object_construct_text_layout_pair_slot_2` | `differential-verified` |
| `0x004807F0` | Move overlapping bytes and return the destination | `move_bytes_notice_record_text_dependencies` | `differential-verified` |
| `0x0040B900` | Write the low argument byte to global byte `0x4AC63C` | `write_global_byte_set_startup_mode_slot_1` | `differential-verified` |
| `0x0040B922` | Test whether global byte `0x4AC63C` equals three | `configuration_byte_is_three` | `differential-verified` |
| `0x0047D1A5` | Read the selected surface width and height from two native renderer arrays | `read_selected_surface_dimensions` | `differential-verified` |
| `0x0047D1CA` | Store the selected surface mode and derive its mask with the native five-bit shift count | `set_selected_surface_mode` | `differential-verified` |
| `0x0047D1F1` | Configure the selected primary surface state and mode-dependent colors | `configure_selected_primary_surface` | `differential-verified` |
| `0x0047D239` | Configure the selected secondary surface state and mode-dependent colors | `configure_selected_secondary_surface` | `differential-verified` |
| `0x0047D281` | Calculate the selected surface clip rectangle with signed bounds and 32-bit wraparound | `calculate_selected_surface_clip` | `differential-verified` |
| `0x0047D308` | Calculate the selected surface pixel offset with optional vertical orientation | `selected_surface_pixel_address` | `differential-verified` |
| `0x0047D3EB` | Plot one clipped pixel through the selected surface's state, color and dirty-rectangle paths | `plot_surface_pixel` | `differential-verified` |
| `0x0047D38D` | Expand packed nibbles or copy mode-7 palette bytes into the native draw buffer | `expand_draw_palette` | `differential-verified` |
| `0x0047D77B` | Draw a horizontal native surface span through the state, mode, palette-mask, offset and orientation paths | `draw_surface_horizontal_line` | `differential-verified` |
| `0x0047D89B` | Draw a vertical native surface span through the selected row stride, state, mode, palette-mask, offset and orientation paths | `draw_surface_vertical_line` | `differential-verified` |
| `0x0047D689` | Intersect signed native rectangles and accept only intersections whose merged center remains inside both inputs | `intersect_surface_rectangle` | `differential-verified` |
| `0x0047DB25` | Plot an explicit pattern pixel through native clipping, surface state and color mode without updating dirty state | `plot_surface_pattern_pixel` | `differential-verified` |
| `0x0047DA09` | Draw a patterned Bresenham line with native endpoint normalization, x86 signed error arithmetic and deliberate input mutation | `draw_surface_line` | `differential-verified` |
| `0x0047D4BE` | Draw a clipped pattern line through surface offsets, span fast paths, diagonal intersection and dirty-rectangle accumulation | `draw_surface_clipped_line` | `differential-verified` |
| `0x0047DBC3` | Apply surface offsets, normalize rectangle coordinates and dispatch solid, outline and pattern rectangle operations | `draw_surface_rectangle` | `differential-verified` |
| `0x0047DC50` | Fill a clipped solid rectangle through all native state branches, including state-four fallthrough, row stride and dirty accumulation | `fill_surface_solid_rectangle` | `differential-verified` |
| `0x0047DD8F` | Fill a clipped rectangle from native eight-byte pattern rows through every drawing state and accumulate its dirty rectangle | `fill_surface_pattern_rectangle` | `differential-verified` |
| `0x0047DF7B` | Draw clipped rectangle edges through the native span paths with the original per-edge selection and early-return rules | `draw_surface_rectangle_outline` | `differential-verified` |
| `0x0047E09B` | Expand or directly read a clipped bitmap, combine it through all native surface states and accumulate the dirty rectangle | `draw_surface_bitmap` | `differential-verified` |
| `0x0047E251` | Capture a clipped surface rectangle through the original packed-mode temporary buffer or direct mode path | `capture_surface_bitmap` | `differential-verified` |
| `0x0047E382` | Expand a clipped one-bit mask through the secondary mode palette, original whole-rectangle fast paths and all fallback blend operations | `draw_surface_masked_bitmap` | `differential-verified` |
| `0x0047E867` | Expand shifted RGB source bytes into logical and native palette entries, update DIB or selected palettes and animate the bounded entry range | `update_animated_palette` | `differential-verified` |
| `0x0047E9F1` | Read BGR palette bytes through the selected mode's palette offset and native eight-bit shift semantics | `read_palette_rgb` | `differential-verified` |
| `0x0047EBA5` | Adjust the deferred surface-update counter and flush and reset the dirty rectangle when the count reaches zero | `update_surface_frame_counter` | `differential-verified` |
| `0x0040EAB7` | Initialize the native text-layout fields and clear its ten-byte tail | `initialize_text_layout_initialize_fixed_text_layout` | `differential-verified` |
| `0x0040E480` | Initialize the fixed text-layout object through `0x0040E48A` | `initialize_fixed_text_layout_main_slot_1` | `differential-verified` |
| `0x0040E48A` | Initialize the fixed text-layout object at `0x492F38` | `initialize_fixed_text_layout_main_slot_2` | `differential-verified` |
| `0x0040E499` | Write signed decimal digits with native x86 division semantics | `write_signed_decimal_digits` | `differential-verified` |
| `0x0040E501` | Write unsigned decimal digits recursively | `write_unsigned_decimal_digits` | `differential-verified` |
| `0x0040EC84` | Store the text color byte and reconfigure the selected secondary surface | `set_text_surface_color` | `differential-verified` |
| `0x0040ECBC` | Store the text tail-color byte and reconfigure the selected secondary surface | `set_text_surface_tail_color` | `differential-verified` |
| `0x0040ED36` | Store the text surface-state byte and reconfigure the selected secondary surface | `set_text_surface_state` | `differential-verified` |
| `0x00473160` | Clear the fixed six-stride object through the original wrapper chain | `clear_fixed_six_stride_main_slot_1` | `differential-verified` |
| `0x0047316A` | Clear and return the fixed six-stride object | `clear_fixed_six_stride_main_slot_2` | `differential-verified` |
| `0x004036E0` | Call the fixed `0x4927F0` identity wrapper | `fixed_identity_main_slot_1` | `differential-verified` |
| `0x004036EA` | Query identity at fixed object `0x4927F0` plus `0x425` | `fixed_identity_main_slot_2` | `differential-verified` |
| `0x0041FEB0` | Call the fixed `0x497AF8` identity wrapper | `fixed_identity_main_slot_3` | `differential-verified` |
| `0x0041FEBA` | Query identity at fixed object `0x497AF8` plus `0x2CB` | `fixed_identity_main_slot_4` | `differential-verified` |
| `0x00483790` | Clear the 257-byte text conversion block and six code-page state fields | `clear_text_conversion_state` | `differential-verified` |
| `0x004269A5` | Round a low-word value up to a low-word multiple with x86 division semantics | `round_up_word_multiple` | `differential-verified` |
| `0x00426EFE` | Find the low-byte value in the 15-entry state table or return `15` | `find_state_slot` | `differential-verified` |
| `0x00479694` | Find a dword in the 512-entry table or return `0xFFFF` | `find_dword_table_index` | `differential-verified` |
| `0x004796DC` | Scan exactly `0x73` `0x24`-byte unit records and return the first index whose offset-zero dword equals the argument, or `0xFFFF` | `find_unit_index_by_field` | `differential-verified` |
| `0x00482F90` | Test indexed font bytes and mask words against required attribute bits | `font_attribute_test` | `differential-verified` |
| `0x0040AF14` | Select an initialization descriptor by the low argument byte | `initialization_block_pointer_offset` | `differential-verified` |
| `0x00426F52` | Age active status slots while resetting the selected slot to zero | `age_game_status_slots` | `differential-verified` |
| `0x00426BD5` | Clear three constructor fields in each fixed status object | `reset_game_status_objects` | `differential-verified` |
| `0x00426C32` | Reset both status tables, the fixed objects and the selected-word sentinel | `reset_game_status` | `differential-verified` |
| `0x004268CC` | Return the fixed default source outside type `0x1000`, otherwise resolve the low twelve bits in the native record table | `status_source_object` | `differential-verified` |
| `0x00426923` | Copy up to fifteen non-digit characters from a typed source record, or discard the default source offset | `release_status_source` | `differential-verified` |
| `0x00426066` | Show the system cursor and set the tracker visibility field only when it is currently zero | `show_tracker_cursor` | `differential-verified` |
| `0x0042608C` | Hide the system cursor and clear the tracker visibility field only when it is currently nonzero | `hide_tracker_cursor` | `differential-verified` |
| `0x004260B2` | Capture the cursor position and packed coordinates, then apply the exact native left and right button transition words | `update_mouse_button_state` | `differential-verified` |
| `0x00426241` | Copy a client point into the tracker, convert it to screen coordinates and set the system cursor position | `position_cursor_from_client_point` | `differential-verified` |
| `0x004262E3` | Apply the indexed cursor-table handle only when the tracker window equals the current active window | `apply_active_window_cursor` | `differential-verified` |
| `0x004263C5` | Pump one native message, validate the active and tracker windows, reject out-of-client cursors and return the first matching interaction-state code | `cursor_window_state` | `differential-verified` |
| `0x004264C1` | Pump messages and return the live client cursor point only for active-window interaction states, otherwise return the saved inactive-window point | `cursor_position_inside_window` | `differential-verified` |
| `0x004265AE` | Resolve the fixed map overlay and fill its complete `0x960`-byte region with the requested byte | `fill_cursor_overlay` | `differential-verified` |
| `0x004265E0` | Resolve a row-strided map overlay slice and fill an unsigned-width and unsigned-height rectangle with the requested byte | `fill_cursor_overlay_rectangle` | `differential-verified` |
| `0x0042666A` | Convert the live client cursor to an unsigned map column and row, reject rows outside two through `0x1B` and columns from `0x50`, then read the tile byte | `cursor_tile_value` | `differential-verified` |
| `0x004266ED` | Copy the complete map overlay to the fixed backup buffer, then clear the overlay through the native fill path | `save_and_clear_cursor_overlay` | `differential-verified` |
| `0x00426728` | Copy the complete fixed backup buffer back into the map overlay | `restore_cursor_overlay` | `differential-verified` |
| `0x0042B81B` | Read the global client cursor cache, prioritize auxiliary-window cursor `0x0C`, then select the reserved-top or caller cursor with the mode-dependent native thresholds | `update_game_window_cursor` | `differential-verified` |
| `0x0042C4CB` | Set the global timing deadline to the native tick plus the doubled 32-bit argument | `start_global_timing_delay` | `differential-verified` |
| `0x0042C4FA` | Return at the timing deadline or on an active cursor interaction, pumping only while both are idle | `wait_for_delay_or_cursor_state` | `differential-verified` |
| `0x0042C522` | Set and wait for a doubled global timing delay only when the argument is nonzero | `wait_for_optional_delay` | `differential-verified` |
| `0x0042C540` | Multiply the argument by `0x1E` and forward the wrapped integer to the cursor hold loop | `run_cursor_hold_scaled_by_thirty` | `differential-verified` |
| `0x0042C557` | Drain renderer messages for operation 2 and pump one window message | `drain_renderer_messages_before_delay` | `differential-verified` |
| `0x0042C56B` | Map native cursor interaction states to left `1`, right `2` or inactive `0` after a message pump | `cursor_interaction_code` | `differential-verified` |
| `0x0042C5C6` | Poll for a mapped cursor interaction with bounded one-unit timing retries | `poll_cursor_with_one_tick_retries` | `differential-verified` |
| `0x0042C600` | Pump while the mapped cursor interaction code remains nonzero | `wait_for_cursor_interaction_end` | `differential-verified` |
| `0x0042C615` | Drain to idle, wait for the next mapped click code and drain again before returning it | `wait_for_cursor_press` | `differential-verified` |
| `0x0042C646` | Run delay-bounded cursor hold iterations, interrupting immediately when a button interaction appears | `run_cursor_hold_iterations` | `differential-verified` |
| `0x0042C733` | Send a native left-button release and alternate hover cursors `10/11` after the timing gate while reserving cursor `0x0C` for the upper region | `begin_hover_toggle_wait` | `differential-verified` |
| `0x0042C89C` | Drain renderer input for operation 1 and pump one window message | `drain_renderer_messages_after_delay` | `differential-verified` |
| `0x00426780` | Initialize selector entry storage and register the fixed reverse-destruction callback | `initialize_selector_entries_and_register_exit` | `differential-verified` |
| `0x0042678F` | Invoke the native forward range constructor with the fixed literal arguments `0xE` and `0x8` and first-word clearing constructor | `initialize_selector_entries` | `differential-verified` |
| `0x004267BE` | Invoke the native reverse range destructor with the fixed literal arguments `0xE` and `0x8` and no-op destructor | `destroy_selector_entries` | `differential-verified` |
| `0x004267D6` | Initialize the default selector object and register the fixed cleanup callback | `initialize_default_selector_and_register_exit` | `differential-verified` |
| `0x004267E5` | Initialize the default selector word to `0x3000` and clear byte offset `4` | `initialize_default_selector` | `differential-verified` |
| `0x0042AAF0` | Initialize writable fields in one `0x40`-byte status record while preserving every unwritten byte | `status_record_constructor` | `differential-verified` |
| `0x0042A5C3` | Unpack eighteen contiguous 16-bit fields into the sparse unit-status offsets and return source `+0x24` | `unpack_unit_status` | `differential-verified` |
| `0x0042A766` | Pack the eighteen sparse unit-status fields into a contiguous buffer and return destination `+0x24` | `pack_unit_status` | `differential-verified` |
| `0x0042A4F5` | Advance the status-record template index, refresh its byte and commit the validated footprint direction and translated coordinates | `advance_status_record` | `differential-verified` |
| `0x0042A361` | Consume one byte-table command from the fixed stream container and apply a movement step or direction store in native order | `process_status_stream` | `differential-verified` |
| `0x00426815` | Initialize all status records and register the fixed reverse-destruction exit callback | `initialize_status_record_objects_and_register_exit` | `differential-verified` |
| `0x00426824` | Construct the `0x81` status records, including the sentinel, with stride `0x40` | `initialize_status_record_objects` | `differential-verified` |
| `0x00426856` | Traverse all `0x81` status records backward through the fixed no-op destructor | `destroy_status_record_objects` | `differential-verified` |
| `0x00481440` | Construct a strided object range forward and destroy completed objects if a constructor throws | `construct_object_range_forward` | `differential-verified` |
| `0x004814E0` | Destroy a strided object range backward and continue cleanup if a destructor throws | `destroy_object_range_reverse_default_destroy_action_objects` | `differential-verified` |
| `0x00481590` | Destroy constructed objects backward before a partially initialized range unwinds | `destroy_object_range_reverse_construct_object_range_forward` | `differential-verified` |
| `0x00427F8E` | Reduce each of 4000 status words from bit 1 into bit 0 | `reduce_status_word_table` | `differential-verified` |
| `0x00427FF2` | Rebuild and sort status objects, draw the flagged 50x80 map-tile layer with the native row-advance rule, render the selected status sprites and restore the clip | `draw_status_map_layer` | `differential-verified` |
| `0x00428160` | Reduce the status word table, overwrite all 4000 map flags with 9 and redraw the status map layer | `redraw_status_map_flags` | `differential-verified` |
| `0x004281B3` | Retain the render frame, redraw the all-9 status map flags and release the render frame | `render_status_map_frame` | `differential-verified` |
| `0x00428857` | Map the selector byte through the complete 256-entry `0x0048B8D0` table, substitute `0x28` for `0xFF`, open `PMAP.E5`, decode the 16-bit-wrapped table value minus `0x28` into the map container data pointer, publish the mapped word at the queried container base, refresh the display, initialize the 80x50 grid and destroy the holder | `load_map_resource` | `differential-verified` |
| `0x00428B05` | Render the status map frame and return zero | `render_status_map_status_record_dependencies` | `differential-verified` |
| `0x00428B11` | Render the status map frame, restore the loaded palette and return zero | `render_status_map_and_restore_palette` | `differential-verified` |
| `0x0042896A` | Scan 128 records for the first active identifier match and return its index or `0xFFFF` | `lookup_status_record` | `differential-verified` |
| `0x004289F8` | Copy resolved record coordinates to the two 32-bit globals and return their native layout pointer | `status_record_coordinates_default_status_coordinates` | `differential-verified` |
| `0x00428A69` | Map resolved record states 0/1 to 1, 2/3 to 3 and all other paths to `0xFF` | `classify_status_record` | `differential-verified` |
| `0x00428B22` | Clear a resolved record's active word and clear the selected word for identifier `0x1000` | `clear_status_record` | `differential-verified` |
| `0x00428B87` | Clear and configure a resolved record, apply its template, redraw the status map and return success | `configure_status_record` | `differential-verified` |
| `0x00428C1E` | Initialize a supplied 64-byte status record, select `0x1000`, set subtype `0x4001` for nonzero `0x1xxx`, install template fields and return the record index low word | `initialize_status_record` | `differential-verified` |
| `0x0042A4B0` | Store the encoded nine-byte template address and zero-extended byte 1 in a status record | `assign_status_record_template` | `differential-verified` |
| `0x00426DB2` | Select the first inactive status record, mark it active, reuse or assign a state slot, age the slot table and resolve the slot data pointer | `create_status_record` | `differential-verified` |
| `0x00428EB0` | Validate and create a record, then select the native fallback position for an invalid footprint before initializing it | `create_status_record_with_fallback` | `differential-verified` |
| `0x00429017` | Scan the first four fixed `0x0E`-byte base records and return the first active coordinate pair | `search_status_record_position` | `differential-verified` |
| `0x0042909D` | Apply the `0x1000` identifier prefix, template bound and two-bit selector mask, then invoke the fixed record-creation path | `create_typed_status_record` | `differential-verified` |
| `0x004290FB` | Return zero only for a resolved record whose field `0x30` equals four | `status_record_is_not_four` | `differential-verified` |
| `0x00426C6A` | Load both map-tile streams from `PMAPOBJ.E5` into a slot and reverse-copy the terrain and mask blocks | `initialize_status_record_slot` | `differential-verified` |
| `0x00426ABD` | Resolve the selected status word, substitute the native `0x80` sentinel for `0xFFFF` and return the record address | `finish_status_record_selection` | `differential-verified` |
| `0x00426AF3` | Return zero for no selection or an inactive selected record, and one for an active selected record | `selected_status_record_is_active` | `differential-verified` |
| `0x00426B35` | Return early when the native checked state already matches the requested state, otherwise update the full menu and conditionally set or clear the first four state bits | `update_checked_game_menu_state` | `differential-verified` |
| `0x00426BA3` | Read selected word `4B0772` and pass it to the checked menu-state update | `update_selected_game_menu_state_menu_state_slot_1` | `differential-verified` |
| `0x00475967` | Replace the game-window menu with the fixed `APPMENU` resource, redraw the menu bar and destroy the previous handle in native order | `rebuild_game_menu` | `differential-verified` |
| `0x004759BC` | Update commands, top-level and submenu enabled states, then draw and repaint the game window in native order | `enable_game_menu` | `differential-verified` |
| `0x00475B17` | Send twelve menu commands with the low word of the parameter and conditionally disable four commands with zero | `send_game_window_commands` | `differential-verified` |
| `0x00475CEA` | Apply check-menu-item clear flag `0x400` to every item below the unsigned count | `clear_menu_check_marks` | `differential-verified` |
| `0x00462650` | Search a native linked list by key and copy the matched value | `lookup_linked_list_value` | `differential-verified` |
| `0x00462765` | Install the base vtable and maintain the live-object count | `initialize_native_object_initialize_text_object` | `differential-verified` |
| `0x0040E290` | Construct a native base object and install the text-object vtable | `initialize_text_object` | `differential-verified` |
| `0x00472820` | Construct a native subobject and install its vtable | `initialize_native_subobject` | `differential-verified` |
| `0x00463BAD` | Construct main/subobjects and initialize native layout fields | `initialize_native_layout_object` | `differential-verified` |
| `0x00463322` | Initialize the native base object and live-object count, clear `+0x0C/+0x10`, install vtable `0x00486F10`, and return the object | `initialize_window_image_object` | `differential-verified` |
| `0x004624CF` | Destroy the owned pointer at offset zero through `0x004727C0`, leaving the owner field unchanged | `destroy_owned_object_native_object_lifecycle_dependencies_slot_1` | `differential-verified` |
| `0x0046250E` | Run the base-class ownership cleanup with the same unlink and free semantics | `destroy_owned_object_native_object_lifecycle_dependencies_slot_2` | `differential-verified` |
| `0x00462696` | Remove the first linked-list node whose key at offset four matches, clear the detached node's next pointer and destroy it | `unlink_window_tracker` | `differential-verified` |
| `0x004628BE` | Unregister a window-procedure holder from the global map, restore the previous `WNDPROC` with `SetWindowLongA(-4)` and clear the old-procedure field | `destroy_base_object_helper` | `differential-verified` |
| `0x0046279F` | Install the base vtable, release the window registration, decrement the object count and destroy the global map when the count reaches zero | `destroy_base_object` | `differential-verified` |
| `0x004727C0` | Run `0x004624CF` member cleanup and optionally free the object, returning the original pointer | `destroy_heap_object` | `differential-verified` |
| `0x004727F0` | Run `0x0046250E` member cleanup and optionally free the object, returning the original pointer | `destroy_base_heap_object` | `differential-verified` |
| `0x0040E1F0` | Forward a composite subobject to the base destructor | `destroy_subobject` | `differential-verified` |
| `0x00463C83` | Destroy the allocation at offset `0x18`, the `0x40`-offset subobject and finally the base object | `destroy_layout_object_native_object_lifecycle_dependencies` | `differential-verified` |
| `0x00475830` | Forward the object to the `0x00463C83` layout destructor | `destroy_vtable_object` | `differential-verified` |
| `0x00475790` | Forward the object through the `0x00475830` windows-object destructor | `destroy_windows_object` | `differential-verified` |
| `0x00475730` | Forward receiver `+0x0C` to the strided layout-range destructor | `destroy_layout_object_invoke` | `differential-verified` |
| `0x004757F0` | Destroy `0x32` stride-`0x34` elements at receiver `+0x1C` through destructor `0x00475880` | `destroy_layout_range_destroy_layout_object` | `differential-verified` |
| `0x0040E120` | Destroy the text subobject at `0x6A8`, then the windows-object chain at `0x14` | `destroy_text_window_object` | `differential-verified` |
| `0x0040D79C` | Construct a `0x6C0` temporary text-window object; scan at most 200 stride-three request slots at receiver `+0x13`; insert the class and selection bytes at the first `0xFF` slot or, when none exists and the class is not `0xFF`, present title mode zero with format pointer `0x0048B288` and initialize unit-detail resource `0x149` from the original class and selection; always destroy the temporary object and return the byte slot index, including `200` on overflow | `insert_campaign_transition_request` | `differential-verified` |
| `0x004756A0` | Destroy windows objects at `0x68` and `0x18`, then the `0xC`-offset subobject | `destroy_text_composite_object` | `differential-verified` |
| `0x004785D6` | Initialize the fixed `0x004B6C78` action-window object, then register the `0x00478606` exit callback | `initialize_action_window` | `differential-verified` |
| `0x00478606` | Destroy the fixed `0x004B6C78` action-window object through the restored `0x00475790` chain | `destroy_action_window_main` | `differential-verified` |
| `0x00468E1A` | Read and compare a dialog integer; return one when equal and translation succeeded, otherwise write the expected value with `SetDlgItemInt` | `sync_dialog_uint` | `differential-verified` |
| `0x00468E67` | Read up to `0x40` window-text bytes and update only when the returned length or exact content differs | `sync_window_text` | `differential-verified` |
| `0x0046A72E` | Increment object dword `0x2C` with 32-bit wrapping and release capture only when held by the window at object offset `0x04` | `increment_and_release_capture` | `differential-verified` |
| `0x00467676` | Resolve the selected condition record's state band, scan exactly `0xAE` configured action records and count low-byte matches against the complete 32-bit selection | `count_action_records` | `differential-verified` |
| `0x0040ACBC` | Delete the global device context and surface field `0x20` when present, then invoke the verified `0x0040B890` surface destructor on the same receiver | `cleanup_bitmap_surface` | `differential-verified` |
| `0x0047126D` | Clean the fixed surface at `0x004B6598` through `0x0040ACBC` | `cleanup_fixed_surface_main_slot_1` | `differential-verified` |
| `0x0047127C` | Clean the fixed surface at `0x004B6058` through `0x0040ACBC` | `cleanup_fixed_surface_main_slot_2` | `differential-verified` |
| `0x0040E250` | Install the text-layout vtable and paired default fields | `initialize_text_layout_object_initialize_text_layout` | `differential-verified` |
| `0x0040E210` | Run the text-layout constructor and install the text-base vtable | `initialize_text_base_object` | `differential-verified` |
| `0x0043E340` | Construct the text composite, initialize the `+0x24` text-layout subobject and install vtable `0x00486710` | `initialize_text_composite_default_construct_composite` | `differential-verified` |
| `0x0046F9BA` | Update the floating-window object and place it from cursor and desktop metrics | `place_floating_window` | `differential-verified` |
| `0x0041F707` | Query MCI status for item 4 when a device is present and report stopped for status `0x20E` or `0x211` | `mci_playback_state` | `differential-verified` |
| `0x0041F76B` | Pause MCI playback with command `0x809` when a device is present | `pause_mci_playback` | `differential-verified` |
| `0x0041F7A1` | Play MCI command `0x806` with notification enabled and the low 16 bits of the window handle, then apply the native post-play state gate | `play_mci_with_notification` | `differential-verified` |
| `0x0041F8BA` | Pause playback through the fixed native MCI object | `pause_current_mci_audio` | `differential-verified` |
| `0x0041F8C9` | Resume playback through the fixed native MCI object using the current game-window handle and preserve the callee result | `resume_current_mci_audio` | `differential-verified` |
| `0x0041F05F` | Initialize the AVI MCI device through the original fixed-object wrapper and preserve the result | `initialize_avi_device_initialize_fixed_avi_device` | `differential-verified` |
| `0x0041F072` | Open the AVI MCI device using type `avivideo` with the native `MCI_OPEN` flags and return one only on success | `initialize_avi_device_run_slot_1` | `differential-verified` |
| `0x0041F3E4` | Mark the player active, seek to the beginning with `MCI_SEEK` and play with the low-word window notification | `seek_and_play_avi` | `differential-verified` |
| `0x0041F6B3` | Query MCI item 4 when a device is present and return one only for paused status `0x211` | `mci_playback_is_paused` | `differential-verified` |
| `0x0041F7FE` | Initialize the AVI MCI device through the alternate wrapper and preserve the result | `initialize_avi_device_run_slot_2` | `differential-verified` |
| `0x0041F0CB` | Unhook the AVI window hook, close MCI playback, clear both player flags, invalidate and update the client window when active | `close_avi_player` | `differential-verified` |
| `0x0041F2DA` | Query the MCI video rectangle, center it in the client area, convert the origin to screen coordinates and place the overlay sixteen pixels below it | `center_avi_overlay` | `differential-verified` |
| `0x0041F80D` | Close the fixed AVI player, rebuild the surface palette and preserve the close result | `close_fixed_avi_player` | `differential-verified` |
| `0x0041F84F` | Center the fixed AVI player's overlay window for the supplied client window | `center_fixed_avi_overlay` | `differential-verified` |
| `0x0046E982` | Enable the parent window, attach the embedded window and set the arrow cursor | `prepare_floating_window` | `differential-verified` |
| `0x00483BC0` | Create the private heap and destroy it if region initialization fails | `initialize_startup_heap` | `differential-verified` |
| `0x00483EA0` | Initialize or append a 4 MiB private-heap region and its tables | `initialize_private_heap` | `differential-verified` |
| `0x00481000` | Dispatch the optional heap retry callback and return one on success | `retry_heap_allocation` | `differential-verified` |
| `0x00480FE0` | Allocate through the private heap with retry enabled | `allocate_heap_block_default_allocate` | `differential-verified` |
| `0x00481020` | Free a private heap block through the native one-argument wrapper | `free_heap_block_default_free_heap_block` | `differential-verified` |
| `0x00481030` | Raise the noncontinuable MSVC C++ exception with object and type metadata | `raise_cpp_exception` | `differential-verified` |
| `0x00481080` | Append a dword to the startup heap vector and grow capacity by 16 bytes | `append_heap_vector` | `differential-verified` |
| `0x00481100` | Convert the nullable vector append result into zero or minus one | `append_heap_vector_boolean` | `differential-verified` |
| `0x00482890` | Allocate with the global private-heap retry flag | `allocate_heap_block_main` | `differential-verified` |
| `0x004828B0` | Retry failed private-heap allocations through the optional callback | `allocate_heap_block_startup_heap_slot_1` | `differential-verified` |
| `0x00482900` | Align and route requests to page blocks or `HeapAlloc` | `allocate_heap_block_startup_heap_slot_2` | `differential-verified` |
| `0x00482940` | Release managed page blocks or external private-heap blocks | `free_heap_block_main` | `differential-verified` |
| `0x00482A20` | Reallocate through page, `HeapReAlloc` or `HeapAlloc` paths | `reallocate_heap_block` | `differential-verified` |
| `0x00482BC0` | Query a managed block or `HeapSize` allocation | `heap_block_size` | `differential-verified` |
| `0x00484010` | Release a region and unlink dynamic metadata | `release_heap_region` | `differential-verified` |
| `0x00484070` | Decommit empty pages up to the requested limit | `reclaim_committed_pages` | `differential-verified` |
| `0x00484140` | Locate a page block header from a heap pointer | `locate_block_header` | `differential-verified` |
| `0x004841A0` | Return a page block to its descriptor and trigger reclamation | `release_page_block` | `differential-verified` |
| `0x00484200` | Search descriptors, commit pages and allocate a small block | `allocate_small_block` | `differential-verified` |
| `0x00484440` | Allocate units within one page using the native page map | `allocate_page_block` | `differential-verified` |
| `0x004845C0` | Grow or shrink one page run and adjust its descriptor | `reallocate_page_block` | `differential-verified` |
| `0x004359F5` | Step from a copied coordinate through the recovered native direction bytes and preserve the shared scratch result | `action_neighbor_coordinates` | `differential-verified` |
| `0x00435884` | Read the separate native occupant table and convert values above `0x72` to the empty-cell sentinel | `action_occupant_at_tile` | `differential-verified` |
| `0x00435BF2` | Build a bounded candidate coordinate, apply the native relationship filter and append the occupant byte | `action_add_direction_candidate` | `differential-verified` |
| `0x00425349` | Copy object byte `0x0C` to `0x0D`, expand through the receiver stored at object dword `8` using unit `+0x0C`, flag `+0x2CA`, output `+0x0E`, the caller mode and fixed `0xFF/0xFF` limits; filter the resulting in-place list through the action condition predicate, compact accepted bytes without a temporary array, and clear only the retained tail up to the original `0xFF` sentinel | `filter_action_candidates` | `differential-verified` |
| `0x0043E3F0` | Select the 0x48-byte action record from the caller's 32-bit index and return its offset 0x2C byte while retaining the selection pointer bits in upper EAX | `selected_action_record_byte` | `differential-verified` |
| `0x0043E480` | Construct all `0x73` native unit records and then register `0x0043E4BE` as their exit destructor | `initialize_unit_records` | `differential-verified` |
| `0x0043E48F` | Construct `0x73` records at stride `0x24` in forward order through `0x004430B0` with the empty `0x0042B510` destructor | `construct_unit_records` | `differential-verified` |
| `0x0043E4BE` | Destroy all `0x73` unit records in reverse order with the empty `0x0042B510` destructor | `destroy_unit_records` | `differential-verified` |
| `0x0043E4D6` | Scan all 0x73 unit records for the first matching 32-bit field, return the index and matched high EAX bits, or return 0xFF when absent | `unit_index_by_field` | `differential-verified` |
| `0x0043E515` | Read unit record offset `0x0F` and map byte `0` to `1`, bytes `1` or `3` to `2`, and every other byte to `0` | `unit_class_code` | `differential-verified` |
| `0x004391DC` | Walk the primary action list, expand or range-score every candidate with the native preferred-candidate bonus, and retain the best low-byte score together with its candidate and action globals | `action_candidate_aggregate` | `differential-verified` |
| `0x0043A4BF` | Award eight for map action codes `0x12` through `0x16`; otherwise read the chance statistic twice only when its first byte exceeds ten and return the second byte minus ten | `action_tile_bonus` | `differential-verified` |
| `0x0041DF70` | Select the `0x48`-byte action record from the unit record's first dword and return the action record byte at offset `0x2B` | `action_record_class` | `differential-verified` |
| `0x0043F8BE` | Return native action-record marker `0x2A` when present; otherwise use the action-record class byte to select one byte from the `0x1B`-byte class table | `action_record_variant` | `differential-verified` |
| `0x00437A04` | Write the range marker and the visibility or blocked map byte, apply the native occupant relationship filter, and return the low-byte map coordinate state | `action_write_range_tile` | `differential-verified` |
| `0x00437BFA` | Expand the four direct neighbor directions through the native coordinate helper and forward the original range-writer arguments | `action_write_direct_neighbors` | `differential-verified` |
| `0x00437C7A` | Expand the four diagonal neighbor directions through the recovered offset table and preserve native call order | `action_write_diagonal_neighbors` | `differential-verified` |
| `0x00437CE9` | Sweep the complete map in native y-major and x-minor order, forwarding only the low byte of each argument | `action_write_entire_map` | `differential-verified` |
| `0x00436586` | Expand one of sixteen native range shapes, manage the secondary candidate list, and preserve the selected-or-last-candidate return behavior | `action_expand_range_shape` | `differential-verified` |
| `0x00437D59` | Scan the four cardinal neighbors and return one when the first occupied neighbor has a different native group classification, unless the selected action record carries marker `0x21` | `action_has_adjacent_opponent` | `differential-verified` |
| `0x00437E2E` | Greedily search the four cardinal neighbors from the second coordinate toward the first, preserving native cost and budget comparisons, destination stop, final-area adjustment and reversed direction output | `action_search_path` | `differential-verified` |
| `0x00438178` | Recursively add block-map weight, reject ineligible units, occupied non-source cells, classes `0x0F`/`0x10` and amounts below nine, and preserve native recursion order | `action_fill_block_area` | `differential-verified` |
| `0x0043F7CF` | Select a movement-cost byte from the unit class row by low-byte action index, reject classes `0x1B` and above, and apply marker `0x22` replacement | `action_movement_cost` | `differential-verified` |
| `0x0040B890` | Forward the fixed ECX surface receiver to destructor `0x00409CAA` with no external arguments and preserve the native thiscall contract | `destroy_surface_default_destroy_surface_slot_2` | `differential-verified` |
| `0x004143AE` | Write action word zero through `0x0042C858` and return the fixed native status seven | `select_zero_action_and_return_seven` | `differential-verified` |
| `0x00472A10` | Forward the nested receiver at offset `0x24` to the verified `0x00472A30` one-word setter and clean one stack argument | `store_nested_u32` | `differential-verified` |
| `0x00472FF0` | Initialize the receiver as a `0x26`-entry render block through `0x004613F3` with zero first three fields and preserve the returned receiver pointer | `initialize_render_block_construct_layout_render_composite` | `differential-verified` |
| `0x0042B422` | Destroy the fixed `0x004AC538` owned handle through the verified `0x004032D0` and `0x00418F49` chain | `destroy_fixed_handle_invoke_slot_1` | `differential-verified` |
| `0x0042B461` | Destroy the fixed `0x004AC640` owned handle through the verified `0x004032D0` and `0x00418F49` chain | `destroy_fixed_handle_invoke_slot_2` | `differential-verified` |
| `0x0042979E` | Forward the no-argument menu refresh to the verified `0x00426BA3` selected-state path | `update_selected_game_menu_state_menu_state_slot_2` | `differential-verified` |
| `0x0041EF70` | Invoke the fixed-object AVI MCI initialization wrapper `0x0041F05F` and discard its result | `initialize_fixed_avi_device` | `differential-verified` |
| `0x0042B4A0` | Release the fixed `0x004AE4BC` owned handle through the verified `0x00418F49` close path | `destroy_fixed_handle_invoke_slot_3` | `differential-verified` |
| `0x00413EE2` | Release fixed window objects, fade the loaded palette with mode one and return one | `release_and_fade_and_return_one` | `differential-verified` |
| `0x004096F2` | Save object field `0x10`, clear it before surface destruction and return the detached 32-bit value | `detach_and_destroy_surface` | `differential-verified` |
| `0x0040AC82` | Clear seven leading words, store wrapped width and height multiples of `0x30` at offsets `0x24` and `0x28`, clear offset `0x20` and return the receiver | `initialize_stride_blocks` | `differential-verified` |
| `0x0040FB78` | Read the nested indexed word, clear offset `0x08` and rebase offset `0x0C` from nested pointer offset `0x20` | `reset_nested_u32_cursor` | `differential-verified` |
| `0x0040FCE2` | Consume two bytes through `0x0040FCB1` and return the first in the low byte and the second in the high byte | `consume_packed_word` | `differential-verified` |
| `0x004183F7` | Validate a packed selector in the object byte stream, then return its word, dword, string pointer or native sentinel while preserving each branch's exact cursor consumption | `select_packed_value` | `differential-verified` |
| `0x004150E7` | Parse a packed action command in fixed selector order, preserving short-integer truncation and cursor consumption, then resolve direct, configured and `0x400..0x402` targets against fixed global `0x004B5DF0` and dispatch commands `0..8` through the native direct or area paths | `dispatch_action_command` | `differential-verified` |
| `0x00414EC4` | Parse selector `0x22`, reject low-word sentinel `0x8000`, otherwise store fixed-state byte `+0x04` and return one | `parse_condition_byte_04` | `differential-verified` |
| `0x00414F03` | Parse selector `0x47`, reject low-word sentinel `0x8000`, otherwise store fixed-state byte `+0x11` and return one | `parse_condition_byte_11` | `differential-verified` |
| `0x00455FFD` | In mode three store the low byte at fixed-state offset `+0x01` and return one, otherwise return `0xFFFFFFFF` | `store_mode_gated_condition_byte` | `differential-verified` |
| `0x00415795` | Respect mode three, conditionally store byte two through `0x00455FFD`, and always return one | `store_condition_byte_two` | `differential-verified` |
| `0x00415890` | Respect mode three, conditionally store byte three through `0x00455FFD`, and always return one | `store_condition_byte_three` | `differential-verified` |
| `0x00415AD7` | Clear all `0x100` indexed command dwords through `0x004184D1` and return one | `clear_indexed_command_dwords` | `differential-verified` |
| `0x00415B0F` | Parse selector four as a dword, reject `0x80000000`, otherwise apply the native optional delay and return one | `parse_delay_dword` | `differential-verified` |
| `0x00415C67` | Parse selector `0x37`, reject low-word sentinel `0x8000`, reset status objects, store fixed-state byte `+0x07` and return nine | `parse_status_reset_word` | `differential-verified` |
| `0x0041A190` | Read configuration byte `0x2A` from the indexed `0x48`-byte action record at `0x004A1B68` and return true only when it is zero | `action_record_configuration_is_clear` | `differential-verified` |
| `0x0041E68F` | Select native surface index zero and refresh the complete selected surface rectangle through `0x0047D340` | `refresh_selected_surface` | `differential-verified` |
| `0x00477ADC` | In mode `3`, scan the `0x73` unit records, require configuration byte `+0x0C`, and return the first whose first dword equals the low 12 bits of the supplied identifier word, otherwise `0xFF` | `find_unit_index_by_action_identity` | `differential-verified` |
| `0x00407907` | Evaluate an indexed `0x19`-byte condition record across state bands `0..3`, including the `+0x17` tag gate and class-table byte lookup selected by owner byte `+0x2B` | `evaluate_action_condition_value` | `differential-verified` |
| `0x0040FD9B` | Read bytes at index plus one and index through `0x0040FD82`, returning high-byte-first 16-bit packing | `read_packed_adjacent_bytes` | `differential-verified` |
| `0x00416DFA` | Clear global dword `0x004B3D10` only when mode byte `0x004AC63C` equals three, then return one | `clear_flag_in_mode_three_and_return_one` | `differential-verified` |
| `0x00418AE0` | Initialize the nested `0x00410910` field block, clear offsets `0x18` through `0x2C`, install vtable `0x00486628` and return the receiver | `initialize_control_window` | `differential-verified` |
| `0x0042F810` | Forward five arguments to the verified six-field initializer `0x0042F840` and return the receiver | `initialize_six_fields_title_string_dialog_dependencies` | `differential-verified` |
| `0x0042FA70` | Forward seven arguments to the verified rectangle initializer `0x0042FAB0` and return the receiver | `initialize_rectangle_initialize_zero_rectangle` | `differential-verified` |
| `0x004430B0` | Invoke the identity helper on receiver offsets `0x06` and `0x09`, store dword `0x0000FFFF` at offset zero and return the receiver | `initialize_identity_object` | `differential-verified` |
| `0x0042B0AF` | Construct all `0x200` `0x48`-byte action records at `0x004A1B68`, then register fixed destructor `0x0042B0F0` | `initialize_and_register_action_records` | `differential-verified` |
| `0x0042B0BE` | Construct `0x200` `0x48`-byte action records in forward order through `0x0042B4B0`, using `0x0042B4D0` for partial-range exception cleanup | `initialize_action_records` | `differential-verified` |
| `0x0042B0F0` | Destroy all action records in reverse order through `0x0042B4D0`, which forwards to the empty `0x0042B510` | `destroy_action_records` | `differential-verified` |
| `0x0042B10B` | Construct all `0x68` condition entries at `0x004A1140`, then register fixed destructor `0x0042B149` | `initialize_and_register_condition_entries` | `differential-verified` |
| `0x0042B11A` | Construct `0x68` `0x19`-byte condition entries in forward order through `0x0042B4F0` | `initialize_condition_entries` | `differential-verified` |
| `0x0042B149` | Destroy all condition entries in reverse order through the empty `0x0042B510` | `destroy_condition_entries` | `differential-verified` |
| `0x0042B161` | Construct all `0x44` action-state records at `0x004AF4C0`, then register fixed destructor `0x0042B19F` | `initialize_and_register_action_states` | `differential-verified` |
| `0x0042B170` | Construct `0x44` `0x46`-byte action-state records in forward order through `0x0042B4F0` | `initialize_action_states` | `differential-verified` |
| `0x0042B19F` | Destroy all action-state records in reverse order through the empty `0x0042B510` | `destroy_action_states` | `differential-verified` |
| `0x0042B1B7` | Construct all `0x35` class entries at `0x004ABFA0`, then register fixed destructor `0x0042B1F5` | `initialize_and_register_class_entries` | `differential-verified` |
| `0x0042B1C6` | Construct `0x35` `0x1B`-byte class entries in forward order through identity constructor `0x0045F710` | `initialize_class_entries` | `differential-verified` |
| `0x0042B1F5` | Destroy all class entries in reverse order through the empty `0x0042B510` | `destroy_class_entries` | `differential-verified` |
| `0x0042B20D` | Construct all `0x1B` class-action records at `0x004AE4E0`, then register fixed destructor `0x0042B24B` | `initialize_and_register_class_actions` | `differential-verified` |
| `0x0042B21C` | Construct `0x1B` `0x3C`-byte class-action records in forward order through identity constructor `0x0045F710` | `initialize_class_actions` | `differential-verified` |
| `0x0042B24B` | Destroy all class-action records in reverse order through the empty `0x0042B510` | `destroy_class_actions` | `differential-verified` |
| `0x0042B263` | Construct all `0x3A` secondary class entries at `0x004AEB68`, then register fixed destructor `0x0042B2A1` | `initialize_and_register_secondary_class_entries` | `differential-verified` |
| `0x0042B272` | Construct `0x3A` `0x28`-byte secondary class entries in forward order through identity constructor `0x0045F710` | `initialize_secondary_class_entries` | `differential-verified` |
| `0x0042B2A1` | Destroy all secondary class entries in reverse order through the empty `0x0042B510` | `destroy_secondary_class_entries` | `differential-verified` |
| `0x0045AA5C` | Resolve a bounded unit identity, require configuration type two, optionally prepare commands zero through six, write an action slot or mask change or apply an axis score cap, then refresh and publish the selected action index | `apply_action_command` | `differential-verified` |
| `0x0045ADE5` | Traverse a byte-coordinate rectangle with X varying fastest, resolve each configured occupied unit, match action-state groups zero through six, and apply the command to every match with preparation enabled | `scan_action_command_area` | `differential-verified` |
| `0x0042B6B2` | Present six-frame LOGO resource 6 in sequence 1,2, draw at `(0,0x28)` with size `0x280x400`, poll loop byte `0x00497A70`, then queue scene three | `present_startup_logo` | `differential-verified` |
| `0x0042BC5F` | Present scene-one LOGO resource 12 in sequence 3,2, draw the full `0x280x1E0` image and queue scene one after prepare and finish calls | `present_scene_logo` | `differential-verified` |
| `0x0042BD60` | Present title LOGO resource zero plus three icon slots, draw the title and icon-query-selected slots at `x = 0xBC + index * 100` | `present_startup_title` | `differential-verified` |
| `0x0042B95E` | Execute the fixed startup sequence through buffer allocation, scene-one logo, startup audio and title, preserving the wrapped window height and returning one | `initialize_startup_scene_run` | `differential-verified` |
| `0x00472EF0` | Forward the receiver unchanged to the native lambda destructor at `0x00472F10` | `destroy_lambda` | `differential-verified` |
| `0x00472F10` | Call `0x0040DF90` with the receiver plus `0xC` and ignore its return value | `destroy_lambda_members` | `differential-verified` |
| `0x00475880` | Call `0x0040E1F0` with the receiver plus `0x20` to destroy the ATL window-module subobject | `destroy_atl_window_module` | `differential-verified` |
| `0x00475620` | Construct the text object at `+0x0C`, the layout objects at `+0x18` and `+0x68`, install vtable `0x00487438` and return the receiver | `construct_text_layout_pair` | `differential-verified` |
| `0x00475700` | Construct the `0x004757B0` window-module table at `+0x0C`, install vtable `0x00487460` and return the receiver | `construct_nested_window_module_table` | `differential-verified` |
| `0x004757B0` | Construct `0x32` stride-`0x34` window modules beginning at `+0x1C`, install vtable `0x00487548` and return the receiver | `construct_window_module_table` | `differential-verified` |
| `0x00473080` | Query the control with message `0x1004`, pass its low-byte result and the caller's action-record pointer through the native nine-dword message `0x1007` request, and discard the insertion result | `dispatch_window_action` | `differential-verified` |
| `0x00475850` | Initialize the base vtable object, construct the nested window-image object at `+0x20`, install vtable `0x004875E0` and return the receiver | `initialize_window_module` | `differential-verified` |
| `0x00472960` | Construct the text-window base object, construct the window-image object at `+0x2028`, install vtable `0x00486FE8` and return the receiver | `construct_text_window_run` | `differential-verified` |
| `0x0043E3A0` | Destroy the windows object at `+0x24` through `0x00475790`, then run the `0x0040E460` cleanup on the receiver itself | `destroy_composite_subobjects` | `differential-verified` |
| `0x0045F6B0` | Run the identity seam at `+9`, initialize the verified text composite, install vtable `0x004867C8` and return the receiver | `initialize_text_composite_run` | `differential-verified` |
| `0x0045F720` | Install vtable `0x004867C8`, clean the inherited `+0x0C` subobject through `0x0040E460`, then call the verified empty `0x0042B510` tail | `destroy_text_composite` | `differential-verified` |
| `0x00472A50` | Construct the text composite object and nested layout at `+0x24`, install vtable `0x00487010` and return the receiver | `construct_text_layout_composite` | `differential-verified` |
| `0x00472AB0` | Construct the nested layout and render block at `+0x54`, install vtable `0x00487038`, clear `+0x50` and copy the paired fields from `+0x28/+0x30` to `+0x2C/+0x34` | `construct_layout_render_composite` | `differential-verified` |
| `0x00472CB0` | Construct the text layout and nested objects at `+0x5C`, `+0xDB4` and `+0xE8C`, install vtable `0x004870E8` and clear `+0x50/+0x54` | `construct_nested_text_layout` | `differential-verified` |
| `0x00472F50` | Construct three render blocks at `+0x30` with stride `0x20` and three window-image objects at `+0x90` with stride `0x14`, install vtable `0x00487278` and initialize the scalar tail | `construct_render_table` | `differential-verified` |
| `0x00472B80` | Destroy the windows object at `+0x24` through `0x00475790`, then clean the receiver subobject through `0x0040E460` | `destroy_layout_windows` | `differential-verified` |
| `0x00472DE0` | Destroy the text object at `+0xE8C`, windows objects at `+0xDB4` and `+0x5C`, then the layout base object in exact native order | `destroy_nested_text_layout` | `differential-verified` |
| `0x004726A0` | Destroy three window-image objects beginning at `+0x90` with stride `0x14` in reverse order through `0x0040E1F0` | `destroy_window_image_range` | `differential-verified` |
| `0x00472600` | Destroy the window-image range rooted at `+0x6A0` through `0x004726A0`, then the windows object at `+8` | `destroy_window_image_roots` | `differential-verified` |
| `0x004726D0` | Destroy the `+0x27C` subobject, the window-image range rooted at `+0x1B0`, then the windows objects at `+0xE0` and `+0xC` | `destroy_nested_windows` | `differential-verified` |
| `0x00472750` | Destroy the `+0x778` subobject, then the windows objects at `+0x6A0` and `+0xC` | `destroy_nested_subobjects` | `differential-verified` |
| `0x00473110` | Run `0x0046E377` on the receiver, release it through `0x00481020` only when bit zero of the flags argument is set, and return the receiver | `destroy_draw_state` | `differential-verified` |
| `0x004728C0` | Construct the text-base object at `+0xC`, the text-layout object at `+0x6A0` and the text object at `+0x778`, clear the receiver dword and byte `+8`, and return the receiver | `construct_nested_window` | `differential-verified` |
| `0x004729C0` | Destroy the window-image object at `+0x2028` through `0x0040E1F0`, then destroy the text-window base at offset zero through `0x0040DF90` | `destroy_window_base` | `differential-verified` |
| `0x0047109E` | Read system color `0x0F` and forward the device context, window, color, rectangle, mode and point to the default background renderer while discarding its return value | `draw_window_background_default` | `differential-verified` |
| `0x0047128B` | Read system color `0x0F` and forward the device context, window, color, mode and rectangle to the default border renderer while discarding its return value | `draw_window_border_default` | `differential-verified` |
| `0x004710C8` | Select the fixed palette, walk the child-window ancestry to the root, resolve the client origin and rectangle, initialize both tiled resources once, then render the system-color or custom-color resource with the native solid-brush fallback and return value rules | `draw_window_background` | `differential-verified` |
| `0x004712B1` | Render a full-client background with a null rectangle through `0x004710C8` and, only when that succeeds, select and delete an empty temporary rectangle region | `draw_window_border` | `differential-verified` |
| `0x0040AD27` | Gate on the fixed selector, reuse or create the global compatible DC, prepare the chosen tile resource, derive signed modulo-`0x30` source offsets, install the tile bitmap and issue bounded `SRCCOPY` blits over the requested rectangle before returning one | `draw_tiled_background` | `differential-verified` |
| `0x0040A83B` | Reuse a cached `0x30`-by-`0x30` tile only when bitmap, colour, mode, resource triplets and selector byte all match; otherwise rebuild the eight-bit surface and palette cache, create or reuse the compatible bitmap, fill the base colour, render every aligned tile and run the exact cleanup and failure paths | `prepare_tile_resource` | `differential-verified` |
| `0x00471FDE` | Read system color `0x0F` and forward the item, mode and point to the verified owner-draw renderer while discarding its result | `draw_window_list_item_default` | `differential-verified` |
| `0x00472000` | Gate owner-draw rendering on item type `0x65`, invoke the native background path with its solid-fill fallback, request text and image metadata through `0x1305`, request item spacing through `0x130A`, center and render an optional image, and invoke the shared text renderer with the native highlight selection | `draw_window_list_item` | `differential-verified` |
| `0x00472281` | Clear and recreate the two-column header, resolve the native global text value, populate both column records, publish the parent-relative rectangle through `0x1328`, derive insets from `GetDialogBaseUnits` and position both valid child windows with `SetWindowPos` flags `0x0C` | `layout_window_columns` | `differential-verified` |
| `0x00472403` | Measure the image-list icon, center it vertically and at either the right or mirrored left rectangle edge, draw enabled images through `0x0040B75F` or disabled icons through `DrawStateA`, preserve the native width-for-first and height-for-mirrored disabled draw quirk, and destroy the disabled icon | `draw_window_image` | `differential-verified` |
| `0x0040BBD0` | Store the first argument low byte in fixed object `0x004AC63C`, query it through `0x0040B8B0`, force byte `+1` to `0xFF` in editor mode or store the second argument low byte, then set transition bit two | `set_startup_mode` | `differential-verified` |
| `0x0040BC37` | Read resource byte `0x004AC63D` before mode byte `0x004AC63C`, initialize cursor mode 14, resolve the mode-specific `0x004AAB80` resource and update its `0x0048BAE0` cache in native order, then select surface zero, restore layout, retain and refresh the frame, load palette mode zero, select surface mode seven, draw the fixed rectangle, wait and restore cursor mode zero | `refresh_startup_display` | `differential-verified` |
| `0x0040BDD7` | Clear transition state `0x004ABF9C`, refresh startup display through `0x0040BC37`, wait through `0x0040BBA8`, and return the resulting complete state | `reset_and_wait_startup_display` | `differential-verified` |

The action-candidate-aggregate function `0x004391DC` adds one
differential-verified function. It preserves the initial `0xFF` global reset,
group-two rejection, the two direct and range candidate paths, cumulative
32-bit direct scoring, the fixed preferred-candidate bonus, the signed
`0x00..0xFF` fallback clamp, strict best-score replacement and the native
low-byte return value. Ten native snapshots compare the result, both selected
globals and every ordered dependency call.

The action-tile-bonus function `0x0043A4BF` adds one differential-verified
function. It preserves the unsigned inclusive map-code range, the strict
greater-than-ten chance gate, the unusual second chance-stat read and the
subtraction of ten. Eight native snapshots compare both read counts and the
exact signed 32-bit result.

The action-record-variant group adds two differential-verified functions.
`0x0041DF70` preserves the first-dword action-record selection and offset
`0x2B` byte. `0x0043F8BE` preserves marker `0x2A` precedence, the fallback
class-table index and the real low-byte return that the decompiler labelled as
`void`. Seven native snapshots cover both selectors, the marker-zero and
marker-value paths, absent markers, class zero and class `0xFF`.

The text-layout group has also passed 51 native differential vectors recorded
in `verification/native-text-layout-cursor.json`. The floating-window placement
and preparation functions pass 18 hidden-process native differential vectors
recorded in `verification/native-window-placement.json`; they cover the object
update, ordered Win32 reads, both screen-height queries, `MulDiv` rounding and
failure results, 32-bit rectangle/coordinate wraparound, target re-reading,
parent enabling, embedded-object attachment, cursor loading, and the final
`SetWindowPos` coordinates and flags.

Fifty-six record and configuration functions in `src/native/game_record.cpp`
have passed 78 native differential vectors recorded in
`verification/native-game-record.json`. That suite covers signed and truncated
indices, triple-stride arrays, 32-bit multiplication wraparound, bit masks,
byte truncation, pointer-return offsets, both variants of the `0x408BE3` unit
record decoder, depth/byte clamps, sentinel-derived paired flags, and the
complete `0x3D10` byte record buffer. The latest vectors also cover the fixed
header remap, count-masked state-band progression and saturation, band-selected
state deltas, all 200 action triplets, both key-binding sentinel checks and the
full action-record initialization. The authoritative address-level inventory
remains `translations/ledger.tsv`.

The thread-lifecycle suite covers 26 entries: 19 implementations in
`src/native/thread_lifecycle.cpp`, six existing scalar field helpers and the
existing no-op member. All 54 native/C++ vectors in
`verification/native-thread-lifecycle.json` pass. The suite
checks suspended creation flags, thread ID and handle writes, priority,
`0x103` exit-code classification, suspend/resume gates, stop-flag exit,
terminate-versus-pump decisions, wait completion, the vector-field
initializer, all three field getters and setters, the no-op member entry,
worker restart, cleanup registration, resource-file loading, `HMxx.E5`
filename selection, fixed map-resource lookup, worker start, selected-value
publication and the elapsed-map-resource wait loop.
Every row compares the complete `0x40`-byte object, return value
and ordered Win32 API event sequence, including deterministic message-pump
callbacks through `PeekMessageA`.

One hundred small native entry points in the trivial-call group have
passed the `verification/native-trivial-calls.json` oracle suite. It exercises
both thiscall and cdecl wrappers, including one-, two- and three-argument
forms, callee stack cleanup, void and 32-bit constants, and the observable
unsigned-byte return at `0x0041C3B0`. Each vector also compares the complete
16,384-byte object buffer after the call. The latest initializer wrappers also
compare fixed globals at `0x492E20`, `0x492E08`, `0x4AE4BC`, `0x4B0772`,
`0x4B69B0` and `0x4B69B4` before and after execution.

One hundred thirty-four scalar accessors and helpers in
`src/native/exact_helpers.cpp` are covered by the same 327-vector suite. The
vectors verify low-16-bit truncation, 32-bit wraparound and signed shifts for
record indexing, nibble and twelve-bit masks, table-address multiplication, and
every classification boundary from `0x26` through `0x35`, including high-bit and
masked-byte inputs, plus explicit unsigned 16-bit and byte return widths and
constant native addresses. Field accessors run against a non-uniform 16,384-byte
object pattern, so an incorrect offset, width or read mutation cannot pass
accidentally. Returned interior pointers are normalized to an offset from the
test object before comparison. The suite also compares complete object state after
the contiguous 32-bit stores, the byte and 16-bit truncating stores, and
`0x0047FA78` writes.

One hundred thirty-seven additional scalar fields in `src/native/scalar_fields.cpp` pass the
same native oracle. They cover byte, 16-bit and 32-bit stores, large object
offsets, indexed writes, zero-initialisation, pointer-return offsets, high-nibble
masking and signed nonnegative classification. The expanded object snapshot is
large enough for every write in this group, so an incorrect offset or width
cannot pass unnoticed.

Four global-state functions in `src/native/game_globals.cpp` are covered by the
same suite. The native worker clears the four modeled executable globals before
the vectors run, and every row snapshots all four afterward. This verifies
stores, clearing and the read-before-write exchange at `0x00480FF0`, including
the second exchange vector that must return the first exchange's value.

The next native group verifies eight small initialization and arithmetic
functions in `src/native/scalar_fields.cpp`: two-field and three-field stores,
unsigned byte division by two, 16-bit mask classification, two sentinel field
initializers and a five-field clear. The full-object snapshots distinguish
correct writes from extra or missing bytes. `0x00461448` is especially covered
to prove that it returns its second argument rather than the object pointer.

The PRNG at `0x0047FAE7` is verified with three consecutive vectors. It advances
global `0x48ECD4` with multiplier `0x41C64E6D` and addend `0x3039`, truncates to
32 bits, and returns bits 16 through 30. Consecutive vectors are required
because the native worker initializes globals only once per suite, matching the
C++ probe's process state.

The differential runner can now inject a buffer through an object pointer and
can substitute caller-owned buffers for external pointer arguments. It compares
every auxiliary byte, requires the injected object pointer to remain unchanged,
and normalizes only the process-specific pointer value after recording that
check. This verifies indirect byte and 32-bit array reads at `0x0040FD82` and
`0x0045F830`, three-byte indexed copies at `0x0040E030`, and the caller-buffer
word copy at `0x0043B490`. For the two copy functions, the returned pointer is
normalized relative to the output buffer and must be exactly the supplied base.

Fifteen additional scalar and caller-buffer helpers now pass the 361-vector
native suite. They cover fixed five-word input and output copies, two-word
setter/getter pairs, an indexed zero test, byte predicates (including the
counter-intuitive zero test at `0x0043FF54`), low-word division, unsigned
remainder arithmetic, saturating byte addition and a full-width range check.
The suite can also patch selected object bytes before a call, allowing both
branches of zero/non-zero predicates and an indexed-field zero test to be
compared instead of relying on the base object pattern.

Native execution corrected an early reading of `0x0042787C`: the low 16 bits
are zero-extended before division, so `0xFFFF` divides to `0x1FFF`. The readable
C++ implementation and tests record the observed native behaviour.

The initialization clear at `0x004297A8` is also differential-verified. The
snapshot now covers `0x4ABF98`, `0x4AF4BC` and the 16-bit global at `0x498074`;
the native and C++ processes initialize sentinels before the suite, then compare
all three values after every vector.

Seventeen further pure functions pass the 475-vector suite. They cover scalar
zero tests, signed and unsigned saturating arithmetic, byte subtraction,
object-field equality checks, a range-limited byte store, a 32-bit pair copy,
C string length/copy and the two global operations at `0x00415C46` and
`0x0041F690`. Vector-level global injection exercises both outcomes of the
global flag checks without sharing state between unrelated cases.

Six further scalar functions pass the 491-vector suite. They verify nested
32-bit field reads through an injected parent pointer, signed positivity of a
nested word, unsigned round-up with 32-bit wraparound, a byte-only bounded
return, low-byte range classification and the exact three-field initialization
write order. Full object snapshots prove that the nested readers do not mutate
the outer object and that the initializer writes only the intended fields.

Twenty-five further CRT cleanup and global initialization entries pass the
516-vector suite. They cover forwarding wrappers, two identity-only calls and
an object initializer that clears byte `0x10` while returning its original
pointer. Ten fixed-object constructor wrappers and their ten callees are also
checked independently; the native and C++ snapshots include the exact byte
changed by every pair, so a mismatched object base or write width cannot pass.

Three further behavior helpers pass the 522-vector suite. `0x00409C11` verifies
the wrapped absolute value of a nested signed word, including the
`0x80000000` negation behavior. `0x0045C0EE` verifies the unsigned doubled-field
division and threshold comparison. `0x0044A842` verifies the MFC pane border
copy at offsets `0x50C`, `0x514`, `0x510` and `0x518`, including non-sequential
source-to-destination order and the callee's four-byte argument cleanup.

Two direction-table helpers pass the 567-vector suite. `0x0044A1D4` is checked
against every accessible entry of the native six-column table, including the
six bytes following its five effective rows. `0x0044A1F9` exercises both scan
directions and verifies the returned column index for zero/one requests and the
rightmost `2`/`3`/`4` entry. The native table bytes, rather than inferred
semantic names, remain the source of truth.

Seven further helpers pass the 597-vector suite. The ASCII entries distinguish
digit classification from lowercase-to-uppercase conversion, including low-byte
truncation at both range boundaries. The nested-object entries exercise aligned
and unaligned reads, scaled indexing and unsigned subtraction followed by a
right shift. The serialization entries verify two-byte copy order and the exact
returned pointer offset. Pointer-consuming `0x0040FCB1` increments both its
counter and its stored buffer pointer; the snapshot now records the normalized
post-call pointer displacement, so a preserve-only check cannot hide an
incorrect `+1` advance.

Eleven more helpers pass the 638-vector suite. Two table-base functions verify
their module-relative addresses, exact record strides, unsigned bounds and
low-byte truncation. The object entries cover vtable initialization, signed
count clamping, wrapped counters, multi-byte field arithmetic and an unsigned
threshold branch. `0x00474290` checks the native unsigned divide after the
multiply wrap and the final `0x10` bias. The remaining entries exercise the
low-two-bit reordering and exact byte/word fill counts for zero, partial and
full caller buffers. Module-relative return addresses are normalized against
the loaded native image, while null returns remain zero.

The generator also treats recovered assembly access width as authoritative for
absolute globals. A hardware write watchpoint proved that `FUN_0041E050`
initialises the palette table at `0x004B1B28` through byte writes emitted by
`FUN_0042FCC6`. Ghidra had labeled the table base as 32-bit storage, so the
draft scaled every index by four, wrote four bytes per element and eventually
overwrote the map-record global at `0x004B4250`. `DAT_004B1B28`,
`DAT_004B422C` and `DAT_004B422D` now use byte storage; the generated draft and
the full-corpus regression test enforce those widths.

Nine further helpers pass the 1,442-vector suite. They cover a low-byte dword
fill, signed three-way C-string comparison, two nested-state classifiers, a
two-block 0x1E-byte copy, and a NUL scan that advances its stored pointer. Three
jump-table predicates are tested for every low argument byte from 0x00 through
0xFF with nonzero high bits, proving that each native selected set and the
masking rule match. State vectors include 0x0D, 0x0E, 0x11, 0x12, 0x3E, 0x3F
and 0xFF. Full object and caller-buffer snapshots distinguish the exact writes
and returned pointer offsets.

Sixteen further pure and object helpers pass the 1,542-vector suite. They cover
word rounding through the native argument order, unsigned ceiling division,
masked word and byte updates, indexed positivity with a fallback field, two
jump-table mappings and the full command-byte set 0x05, 0x06 and 0x19 through
0x1D. Native execution corrected an initial argument-order assumption in
0x004269F6: the first argument is the multiple and the second is the value.
The vectors also verify truncation to the low byte or word, unsigned
multiplication wraparound before division, branch priority when multiple flags
are set, and exact object writes through complete snapshots.

Five further helpers pass the 1,580-vector suite. Two text-table entry points
verify every distinct native lookup result, including the default value and
the returned input byte; the pointer variant also checks its exact advance.
The divide-by-10,000 entry distinguishes the quotient and remainder branches
using only the low selector word, including `0xFFFFFFFF` unsigned arithmetic.
Two global-state entries verify guarded bit clearing at `0x498070` and strict
comparison of both coordinate bytes against `0x4B422C` and `0x4B422D`. The
native worker now snapshots and injects those globals so an incorrect mask,
branch direction, address width or equality boundary cannot pass.

Six further helpers pass 32 targeted native vectors. Two object scans exercise
all 200 three-byte entries, including the 0xFF sentinel and both table
boundaries. The remaining entries cover the modulo-three threshold classifier,
a low-16-bit reverse copy, bounded C-string length at zero and every
null-boundary case, and decimal/sign/octal/hexadecimal integer parsing with
wrap-preserving 32-bit arithmetic. Complete object and caller-buffer snapshots
make extra writes and incorrect traversal endpoints observable.

Three wide-call helpers pass 18 targeted native vectors. The differential
supports six external arguments and six caller-owned buffers, including
callee stack cleanup of five arguments. The vectors verify six-field object
initialization and shift wraparound, nibble expansion at even and odd widths,
and bit expansion at partial-byte boundaries across multiple rows, with the
foreground/background bytes and complete output buffers compared exactly.

Ten further scalar helpers pass 23 targeted native vectors. The differential
now supports seven external arguments, including callee cleanup of seven
stack arguments. The vectors cover state-predicate branch combinations, three
object initializers, every state-class boundary, masked indexed triplet stores,
both indexed byte scans with match/miss/empty cases, and seven-argument
rectangle initialization with shift wraparound. Complete object snapshots make
unexpected fields and incorrect store offsets observable.

Ten additional helpers pass 27 native vectors. Coverage includes two object
initializers, fixed-stride and selector-table searches, selector-based byte or
dword reads, bounded non-digit extraction, a two-buffer replacement copy, and
clamped progress arithmetic using native unsigned division. The nested
allocation helper verifies both explicit-size and bit-aligned computed paths,
including the 16-bit row width and 32-bit multiply wraparound.

Ten further grid, record and buffer helpers pass the 1,700-vector suite. They
cover two fixed-cell lookup grids, decimal appending, palette byte conversion,
five signed-word import/export fields, row reversal, a 200-entry triplet scan,
surface initialization, and a 27-byte record-prefix copy. The decimal helper is
tested through its recovered eight-digit buffer boundary; larger values overwrite
native stack state and are not valid reconstruction inputs. Complete object and
caller-buffer snapshots verify the exact writes and returned pointer offsets.

Ten wrapper and return-value helpers pass the 1,713-vector suite. Six entries
verify object return identity, fixed-offset subobject queries and the exact
clear operations performed before returning the original pointer. Two entries
verify word predicate queries against object offsets `0x3D04` and `0x3D08`.
One entry verifies a two-field initialization followed by a byte clear, and
one verifies the complete 32-bit `0x68` boundary for the 25-byte fixed-record
table rather than truncating the index to a byte.

Seven pixel-operation helpers and three global-state helpers pass 19 targeted
native vectors. Coverage
includes multi-row source and destination strides, XOR and nonzero-copy mode 7
versus negative 32-bit modes, whole and partial packed-bit expansion, odd
source widths, zero/one/general PRNG limits, byte truncation at `0x103`, and
the exact three-valued global-byte predicate. Native snapshots include the new
global byte and both caller buffers.

Eleven further input, text and memory helpers pass 45 new native vectors,
bringing the scalar-call suite to 1,777 vectors. The vectors fill the complete
16-word input ring, prove wrap and full-queue rejection, exercise byte-to-word
enqueueing, radix formatting, every option flag and numeric suffix, decimal and
dot-fraction scanning with pointer advancement, controlled PRNG thresholds,
string appending, and overlapping forward moves. Native and C++ snapshots now
include all queue counters and entries, restore injected pointer-machine bytes
after recording their normalized displacement, and can point the second
argument into the first caller buffer to verify overlap behavior directly.

Six further image-memory and signed-formatting helpers pass 15 targeted
vectors, bringing the suite to 1,792 vectors. They verify mode-dependent image
clearing, zero-row handling, high-byte truncation in strided fills, the
opposite destination/source stride mappings at `0x0047F649` and
`0x0047F794`, decimal sign emission for negative and minimum signed values,
hex formatting without a sign, and overlapping moves through `0x004807F0`.

One key translator and three character-output helpers pass 25 targeted vectors,
bringing the suite to 1,817 vectors. They verify every directional-key mapping,
numeric-key translation, unknown-key rejection, high-word truncation, positive,
zero and negative repeat counts, zero padding, empty and negative-width strings,
and optional sign and leading-digit output through the verified input callback.

The integer-field formatter `0x0047FEE2` passes 16 targeted vectors, bringing the
suite to 1,833 vectors. Coverage includes decimal, octal and hexadecimal radix,
precision padding, plus, space, zero and overridden prefixes, left and centered
alignment, zero-width and under-width returns, alternate radix prefixes, and the
native rule that uppercasing changes only the first unprefixed hex letter.

The string-field formatter `0x00480061` passes 13 targeted vectors, bringing the
suite to 1,846 vectors. Coverage includes automatic length selection, precision
truncation and reset above the string length, empty strings, left, centered and
combined alignment flags, zero padding, odd center widths, and under-width
fields.

The message dispatcher `0x00480138` passes 18 targeted vectors, bringing the
suite to 1,864 vectors. Coverage includes literal and escaped text, `%c`, signed
decimal, unsigned decimal, octal, lower and upper hexadecimal, alternate
prefixes, leading and trailing literals, space and plus signs, zero padding,
left and centered alignment, and numeric precision.

The cursor digit parser `0x0040EA71`, global-word thiscall predicate
`0x0041F480`, terminated byte-string copier `0x00481190`, and code-page mapper
`0x00483730` pass 17 additional native differential vectors, bringing the suite
to 1,881 vectors. Coverage includes empty and multi-digit input, advancing the
caller cursor, matching and failing global/flag combinations, preservation of
the object field on failure, empty and embedded-zero strings, high source bytes,
and each mapped and unmapped code-page branch.

The indexed member-address resolver `0x004826F0` passes three targeted native
differential vectors, bringing the suite to 1,884 vectors. Coverage includes an
active nested member, a negative index sentinel, zero-valued member data, and a
large base delta whose 32-bit result wraps.

The renderer-state pair `0x0047D1A5`/`0x0047D1CA` and text-conversion clear
`0x00483790` pass 32 targeted native differential vectors, bringing the suite
to 1,916 vectors. The differential model now preserves the relative layout of
the renderer's zero-initialized BSS arrays instead of rebuilding them as
unrelated C++ containers. Coverage includes several non-zero indices, two
output pointers, signed mode branches, `SAR` values around zero and negative
arguments, the x86 five-bit shift-count mask, and the complete 257-byte clear
region plus all six adjacent code-page fields.

The adjacent renderer functions `0x0047D1F1`, `0x0047D239`, `0x0047D281` and
`0x0047D308` pass 48 additional targeted native differential vectors, bringing
the suite to 1,964 vectors. Coverage includes both surface color modes, signed
and wrapped indices, primary and secondary parallel arrays, complete 16-byte
clip structures, negative and overflowing origins, signed right/bottom bounds,
both vertical-orientation branches and 32-bit multiply/add wraparound.

The draw-palette conversion at `0x0047D38D` passes 13 further native vectors,
bringing the suite to 1,977 vectors. It verifies mode 7 direct copying, normal
packed-nibble expansion, zero and wrapped shift counts, and the exact 192-byte
range `0x4BD060..0x4BD11F`. That range deliberately stops before the adjacent
clip array at `0x4BD120`; treating the palette as a larger block corrupts clip
state and was caught by the full-suite snapshot.

The text-layout initializer `0x0040EAB7` and six fixed-object wrapper entries
pass seven targeted native vectors. The initializer preserves all fields not
named by the original stores and clears exactly ten bytes at offset `0x40`.
The differential model now snapshots the 121-byte object at `0x4B6930`, so the
wrapper chain is verified against non-zero input and a byte-for-byte zeroed
result rather than merely observing that the calls return. The complete suite
now passes 1,984 native/C++ snapshots with output SHA-256
`9003AD8992C1A6B0008B8DE5AC097457111C326411912139618D32986A8A234D`.

The fixed text-layout entry points `0x0040E480` and `0x0040E48A`, the three
text-surface setters `0x0040EC84`, `0x0040ECBC` and `0x0040ED36`, and the
signed/unsigned decimal writers `0x0040E499` and `0x0040E501` add seven
differential-verified functions. The decimal vectors compare the returned
digit count, the advanced caller cursor and the complete 64-byte output buffer,
including the native signed-division behavior of negative inputs. The surface
setters compare the selected secondary-surface arrays and all three color/state
bytes after the nested renderer call. The complete text-layout suite now
passes 51 snapshots with output SHA-256
`0BF16C1955C43015BDF6F7AABD34C59046D8EA498F58562E1C757A7B8004A1A2`.
The five lookup and state helpers `0x004269A5`, `0x00426EFE`, `0x00479694`,
`0x00482F90` and `0x0040AF14` add 28 targeted native differential vectors.
They compare zero-extension and x86 `IDIV` rounding, all 15 state slots, all
512 dword entries, the complete 257-byte font-byte area and all 256 font-mask
words, plus every initialization-descriptor branch. Module-relative descriptor
returns are normalized only at the probe boundary. The complete scalar-call
suite now passes 2,017 native/C++ snapshots with output SHA-256
`2E601F44D81D1FDE9E316825E896FF2D7BAAD239A7E0F083E8FD3069B3194CB9`.

The game-status functions `0x00426F52`, `0x00426BD5` and `0x00426C32` add six
differential vectors covering target-slot reset, active-slot aging, `0xFF`
saturation, a target outside the 16-bit slot range, and complete reset of all
15 state bytes, 15 age bytes, 128 fixed `0x40`-byte objects and the
`0x49CEE4` word. Native and C++ snapshots compare every one of the 8,224
affected state bytes. The complete scalar-call suite now passes 2,023
native/C++ snapshots with output SHA-256
`99345E207F4474CA278EAAA175534DE5A8321CF2A12791B235E34F6343AB6DE9`.

The native object functions `0x00462650`, `0x00462765` and `0x0040E290` add six
differential vectors. The linked-list cases cover an empty list, first-node
match, second-node match and a missing key while comparing the output buffer.
The constructor cases compare the full object snapshot and the `0x4B68C8`
live-object counter through both an all-ones wrap and a non-zero initial value.
The text-object constructor is verified to run the base constructor before
replacing the `0x486F00` vtable with `0x486580`.
The complete scalar-call suite now passes 2,029 native/C++ snapshots with
output SHA-256
`EE5AB21A54991930356FE9D689F07564BB394BA18346B554BD5292012F1A696D`.

The constructor chain `0x00472820`, `0x00463BAD`, `0x0040E250` and
`0x0040E210` adds four full-object differential vectors. They cover main and
`+0x40` subobject vtables, the native object counter across wrap and non-zero
starts, every initialized layout field, the byte-width clear at `+0x14`, and
the paired default values copied by the text-layout constructor.
The complete scalar-call suite now passes 2,033 native/C++ snapshots with
output SHA-256
`1DADBC41104499A6CDA8E43FF290EF9F108DAFB1AA34EC439CECE314F9B20ED7`.

The CRT primitives `0x004813C0`, `0x00481280`, `0x00484B60` and `0x00480B30`
add 14 targeted native differential vectors. They cover empty and non-empty
strings, early terminators, the exact `-1/0/1` byte comparison result, zero and
non-zero copy counts, null padding, low-byte truncation of the fill value, and
return of the original destination pointer. Both the 32-bit and 64-bit unit
suites pass in addition to the native/C++ snapshots.

The palette transform `0x00480788` adds six native differential vectors. The
disabled case leaves all 32 bytes untouched; the enabled paired mode expands
sixteen big-endian words and ORs the doubled result back into both bytes; the
single-byte mode applies `value | (value << 1)` to the first sixteen bytes.
Cases cover zero, patterned and all-ones inputs, a non-zero mode word, and the
shared `0x4BCC3C` switch byte.

The palette-bit expansion `0x0047D723` adds six differential vectors across
surface modes 0, 4, 5 and 6, including a non-zero selected-surface index. The
native and C++ snapshots compare all sixteen generated palette indices for the
`0x8001`, `0x00F0`, `0x0F0F`, `0xFFFF`, zero and alternating bit patterns.

The horizontal span renderer `0x0047D77B` passes fourteen native vectors across
all six surface states, mode-7 XOR, every palette-mask operation, negative and
single-pixel spans, a span longer than the sixteen-byte mask, source offsets,
positive vertical orientation and a non-zero surface slot. Snapshots compare a
complete 16 KiB framebuffer CRC and verify that this lower-level routine leaves
the caller-owned dirty rectangle unchanged.

The vertical span renderer `0x0047D89B` passes the same fourteen-way state and
boundary matrix while advancing by the selected surface row stride at
`0x004BA570`. Its full-framebuffer snapshots verify the distinct vertical pixel
addresses, orientation branch, offset handling and caller-owned dirty rectangle.

The rectangle intersection helper `0x0047D689` passes twelve native vectors.
It verifies the four signed max/min output bounds, the x86 wrapped center sum,
truncation-toward-zero division, inclusive containment in both source
rectangles, disjoint axes, corner contact, containment direction and positive
and negative overflow cases.

The explicit-pattern pixel helper `0x0047DB25` passes fifteen native vectors.
It verifies all surface states, mode-7 XOR, masked replacement and inclusive
clip gates. Unlike `0x0047D3EB`, it deliberately leaves caller-owned dirty
state untouched; the complete framebuffer CRC and sentinel rectangle prove
that distinction.

The Bresenham line helper `0x0047DA09` passes fourteen native vectors. It
verifies both major-axis branches, all endpoint normalization directions,
shallow and steep slopes, 16-byte pattern wrapping, clipping, mode-7 XOR and
the exact post-call mutation of the four-integer input array. Complete
framebuffer CRCs and sentinel dirty rectangles prove that it delegates drawing
to `0x0047DB25` and leaves dirty-rectangle ownership to its caller.

The clipped-line helper `0x0047D4BE` passes twenty-two native vectors. It
verifies surface offsets, bitmask expansion, all six drawing states, horizontal
and vertical span fast paths, diagonal intersection, clipping, disjoint lines,
reversed endpoints and dirty-rectangle accumulation. Each snapshot compares the
complete 16-byte pattern mask, all four dirty-rectangle fields, the selected
framebuffer CRC and the unchanged update mode.

The solid-rectangle suite covers `0x0047DC50` and dispatcher `0x0047DBC3` with
twenty-two native vectors. It verifies clipping, all drawing states, the
non-obvious state-four fallthrough, primary and tail colors, x86 coordinate
wraparound, vertical orientation, selected-surface offsets, reversed rectangle
normalization, all three dispatch modes and the no-op invalid mode. Every
snapshot compares the complete framebuffer CRC and dirty rectangle.

The patterned-fill helper `0x0047DD8F` passes nineteen native vectors. It
verifies one-to-four-row pattern periods, all drawing states, zero-mask
replacement, mode-7 XOR, vertical orientation, clipping, disjoint rectangles
and non-zero surface selection. Each snapshot compares the complete framebuffer
CRC and all four dirty-rectangle fields.

The rectangle-outline helper `0x0047DF7B` passes eighteen native vectors. It
verifies every clipped-edge combination, all drawing states, single-point,
one-row and one-column rectangles, non-zero surface selection and the native
edge-selection quirk where a rectangle encompassing the full clip region draws
no edge. Snapshots compare the complete framebuffer and dirty rectangle.

The bitmap suite covers `0x0047E09B` and `0x0047E251` with twenty-two native
vectors. It verifies 4bpp expansion, mode-7 direct pixels, all six draw states,
surface offsets and orientation, independent draw and capture clip tables,
packed and direct capture destinations, clipping and non-intersection. Every
snapshot compares framebuffer CRC, bitmap CRC, sampled bitmap bytes and all
dirty-rectangle fields.

The code-page resolver `0x004836E0` adds five targeted native differential
vectors. They verify that every call first clears the request flag, positive and
unrecognized negative code pages are returned unchanged, `-2` and `-3` dispatch
to the native OEM and ANSI code pages and set the flag, and `-4` returns the
global code page at `0x4BCCD0` while setting the same flag.

The code-page initialization chain `0x004834D0`, `0x004837D0` and
`0x004839B0` passes twelve initialized-process native differential vectors.
Coverage includes the built-in Shift-JIS, GBK, UHC, Big5 and Johab tables,
Latin-1 through `GetCPInfo`, code-page zero, invalid input, the same-code-page
early return and the default ANSI entry point. Snapshots compare all 257
classification bytes, all 256 case-conversion bytes, the code-page/LCID fields,
the three built-in range words and both CRT API-mode caches. The differential
runner now defers only this CRT-dependent group until the original process has
reached its real `0x4839B0` startup call, while keeping the process window
hidden and audio imports muted; the original entry is skipped after sampling
so startup cannot alter the captured state.

The private-heap startup pair `0x00483BC0` and `0x00483EA0` now passes a
hidden-process native differential test. The first call is sampled directly at
the original `0x00483BC0` return before any game window or audio starts. The
test verifies the real `HeapCreate`/`VirtualAlloc` path, the static descriptor
at `0x0048F568`, the numeric meaning of its offset `0x10` field, the second
call's dynamic `0x2020`-byte descriptor insertion, both 4 MiB reservations, all
1024 descriptor entries, and all sixteen committed page headers. Pointer fields
and each page free-list pointer are normalized to their structural relationship
before the complete descriptor and committed-memory hashes are compared.

The heap retry dispatcher `0x00481000` passes three targeted native vectors:
the callback is skipped when global `0x4BCC48` is null, a matching callback
argument returns one even when the callback itself returns another non-zero
value, and a callback returning zero is normalized to zero. The injected native
callback verifies the exact 32-bit allocation size argument, while the C++
probe checks the same paths and restores the shared global after each call.

The private-heap allocator chain `0x00482890` through `0x00484440` now passes
a deterministic native/C++ sequence across two initialized heap regions. The
probe requests 256 aligned 30-unit blocks, verifies page-boundary return
addresses, releases every block in reverse order, observes the 32-page reclaim
threshold and its 16-page decommit limit, reuses the resulting hole with a
zero-length request, and checks that a failing oversize request calls a native
retry callback exactly twice before returning zero. Descriptor tables, page
maps, current/cursor/candidate fields, reclaim counters, and all committed page
headers are compared as normalized snapshots. This also distinguishes the page
header's own availability counter from the descriptor budget, preserving the
native behaviour after a block is returned while the page-level cursor remains
at its post-allocation position.

The heap resize and size-query path adds native vectors for null-to-allocation,
allocation-to-zero, in-page growth into a released neighbour, in-place shrink,
the native equal-unit fallback that moves the block, blocked growth that copies
through a new managed allocation, external `HeapReAlloc`, and `HeapSize` on
both managed and external blocks. The pageless realloc path never falls through
to `HeapAlloc`; only managed blocks use that fallback. The full 32-page release
also removes the second dynamic descriptor and resets the current descriptor to
the native previous-list neighbour before the normal state hashes are compared.

The palette rebuild chain `0x0047F445`, `0x0047F56C`, `0x0047C754` and
`0x0047CD4F` passes eleven native differential vectors. The snapshots compare the complete
`0x400`-byte palette and native-entry blocks, palette range globals, returned
palette handles and every ordered GDI call. Coverage includes the system-color
reservation window at low, middle and high ranges, odd `GetDeviceCaps` results,
the all-black reserved-entry realization path, a zero initial palette, one and
two legacy DIB surfaces, both zero and non-zero `RealizePalette` results, and
two independently seeded color-cube initialization states.

The memory-bitmap helpers `0x0047F33E`, `0x0047F36E`, `0x0047F975` and
`0x0047F9B6` pass eleven native differential vectors. The suite replaces the
nine involved GDI and global-memory APIs with ordered callbacks and compares
the complete `BITMAPINFO` and holder buffers. Coverage includes compatible-DC
creation failure, screen-DC release after both outcomes, bit-depth querying,
allocation-mode gating, an occupied holder, global-allocation failure, a null
lock result, all release-state branches and preservation of bytes outside the
documented fields.

The surface-creation suite passes fifteen native differential vectors for
`0x0047EE0D` and `0x0047EE63`. The creator snapshots compare the complete
initialized `BITMAPINFO` header, all sixteen width, height, object,
retained-object, orientation and height-delta slots, the returned DC and the
ordered GDI sequence. The resize snapshots verify the single saved-index
dimension writes, the width `-1` fast path, teardown order, rebuild failure,
post-rebuild selected-index reload and the conditional draw base restoration.

The renderer-setup suite passes eight native differential vectors for
`0x0047CB16`. It compares the initialized early return, zero and negative
surface counts, first and middle creation failures, all sixteen successful
surface slots, retained bitmap selection, palette installation, font and
one-bit DIB creation, main DC mapping and metrics, and the OS platform flag.
The complete `0x38`-byte `TEXTMETRICA` state is included; this pass corrected an
older `0x60`-byte test extent that also described the native draw-palette tail.

The renderer-registration suite passes six native differential vectors for
`0x0047CA88`. It compares the returned previous surface index, incremented
surface count, selected index, complete sixteen-entry width and window arrays,
and the ordered selected-surface and game-window resize calls. Boundary cases
cover first, middle and sixteenth slots, negative dimensions and the exact
`0 -> 0x8000`, non-zero `-> 1` window-flag conversion.

The window-state suite passes eleven native differential vectors for
`0x0047C0E9`, `0x0047257E` and `0x0047252B`. It replaces the visibility, show,
send, invalidate, update and parent APIs with ordered callbacks and verifies
every visibility gate, all hidden and visible combinations, both hide calls and
the popup command `WM_COMMAND 0x0111`, identifier `0x9CBD`, parameter zero. It
also verifies the repaint routine's direct branch, game-window order across
`0x004B6014`, `0x004B6018` and `0x004B5FDC`, null-handle calls and ignored
high-bit update return. The reparent row verifies the exact parent/child pairs,
surface `0x15`, mode `7`, pixel `(0,0)`, restoration to the game window and
selection of surface zero, including a null child handle.

The cursor-position suite passes four native differential vectors for
`0x4261DD`. It compares the returned tracker offset, both returned coordinates,
the complete `0x28`-byte tracker and ordered `GetActiveWindow`, `GetCursorPos`
and `ScreenToClient` calls. The window-hit suite passes six vectors for
`0x47C156`, composing that helper with ordered rectangle and visibility calls;
it covers main-window rejection, hidden popups, popup and secondary hits,
inclusive right/bottom edges, and both result-one paths.

The character-glyph dispatch suite passes five native differential vectors for
`0x47E698`. It replaces `0x47E6B9` with an ordered 32-byte builder and compares
the complete output plus the exact recomposed character for ASCII, zero high
byte, mixed high bits, `0xA1A1` and discarded upper-word inputs.

The glyph-bitmap suite passes six native differential vectors for `0x47E6B9`.
It verifies the blank early return, exact `PatBlt`, background, text-color and
text-output arguments, `GetDIBits` geometry, full and partial row reversal, the
odd-offset even-address write behavior and negative metric clamping.

The same differential pass exposed a recovered-signature error in
`0x0047F3E6`: the shipped body ends in `ret 8`, and `0x0047CAE3` supplies a
24-byte `BITMAP` output buffer before the object handle. Both the readable
implementation and the wrapper suite now pass that caller buffer explicitly.
The complete 38-vector image-wrapper suite was rerun after the correction.

The window-procedure suite passes six native differential vectors for
`0x0047EF5F` and `0x0047F304`. It replaces paint, palette, default-window,
activation, destruction and process-exit calls with ordered callbacks and
compares the window callback hand-off, message result, shutdown flag, selected
surface index, input queue, mouse-button state and exit code. The activation
vector also corrected the callback storage: `WM_ACTIVATE` uses `0x4BC010`,
while `WM_CLOSE` uses the separate `0x4BC014` hand-off.

The record-validation suite passes 33 native differential vectors for
`0x407A09`, `0x407AF2` and `0x41FEC9`. It covers the two early tagged slots,
the trailing tagged slot, last-match value resolution, the 104-entry fallback
scan, low-byte unit masking, HP rejection, hidden-versus-visible diagnostics,
and the distinct weather gates for action classes `0x40`, `0x41` and `0x42`.
The native comparison also caught that `0x40` requires bad weather and `0x41`
requires sunny weather, reversing an ambiguous reading of the decompiler's
merged condition.

The action-validation suite passes 51 native differential vectors for
`0x420422`. It covers every action group and jump-table default, the
state-byte gate, field comparisons, target record masks, range thresholds,
the self-target rule and the two-stage `0x425AF0`/`0x43FF54` target checks.
The native call trace also required explicit left-to-right captures in the
field comparisons because C++ leaves equality operand evaluation order
unspecified.

The action-range suite passes 41 native differential vectors for `0x43B470`,
`0x43FFED` and `0x420BBD`. It covers actions `0x17` through `0x38`, including
the class-gated `0x18`/`0x1A` selection for `0x1B`, `0x1C`, `0x35` and
`0x36`, plus the jump-table default and low-byte target masking. The native
trace corrected `0x43B470`: it reads the action index directly from the first
32-bit unit field and does not call the `0x45F670` accessor.

The tile-lookup suite passes 18 native differential vectors for `0x435991`.
It constructs the native `0x4AEB38` map container, exercises the exact
`0x640`-byte map header and unsigned byte-coordinate gates, and compares the
returned action byte plus the ordered `0x47FA40` container access. Coverage
includes first and last cells, non-square maps, zero dimensions, the `0xFF`
out-of-range sentinel, high-bit input truncation, both `0x00` and `0xFF` map
bytes, and exact width/height boundaries for 16x16 maps.

The action-eligibility suite passes 20 native differential vectors for
`0x4390EF`. It verifies the two validation short-circuit paths, action-state
table indexing, unit-record indexing, the opposite-allegiance requirement for
state zero, the matching-allegiance requirement for state one, and the
validate-only behavior of every other state value.

The action-selection suite passes 15 native differential vectors for
`0x439522`. It verifies action-table indexing, the disabled fast path, every
inclusive boundary from `0x27` through `0x39`, both sides of the range, low-byte
masking, and non-binary branch-flag values.

The action-affordability suite passes 20 native differential vectors for
`0x43A1F4`. It verifies the zero-resource fast path, both action-index regimes,
the `0xAE` boundary, exact resource thresholds, projected-field overflow,
dword action indices above 255, and both class-based veto paths.

The action-candidates suite passes 10 native differential vectors for
`0x435AAD`. It verifies the direct two-byte seed, both neighbor-expansion modes,
all forwarded limits, return-cursor offsets and low-byte argument semantics.

The candidate-expansion wrapper `0x43652E` is also covered by 10 native
snapshots. Its reconstruction copies the indexed unit record's coordinate pair
from offset `+6`, preserves 32-bit input masking and little-endian word
packing, forwards every callback argument, and returns the expansion cursor
without rewriting it.

The candidate generator `0x435D06` is covered by 12 native snapshots spanning
all seven shape selectors and the out-of-range selector. The suite records every
neighbor lookup, occupant lookup, group test and direction-callback coordinate,
and compares the full output buffer. This specifically locks the assembly-level
filter semantics: selector `0` emits the opposite group, `1` emits the matching
group, and `2` emits every occupied tile. It also covers sentinel limit
substitution, five-step repetition, byte wrapping and the complete shape-6
perimeter.

The action-stat group `0x00407126` through `0x004071EA` and
`0x0043F4FE` through `0x0043F67F` adds ten differential-verified functions.
The first five reproduce the class-zero through class-four record writers,
including the separate 400 and 300 limits. The unit-stat selectors preserve the
action-index lookup, native quality-band adjustment and final 400 clamp.

The action-chance function `0x0043F84D` adds one differential-verified
function. The native trace confirms that it reads the class once for the
`< 0x1B` gate and again for table selection, obtains the coordinate pointer at
unit-record offset `+6`, looks up the map action byte, indexes the
`0x4AE4E0 + class * 0x3C` table and converts the selected `0xFF` sentinel to
zero. Fifteen snapshots cover both class reads, the un-rechecked second class,
table row selection, action-code boundaries and the sentinel mapping.

The action-priority function `0x0043B73F` adds one differential-verified
function. Its reconstruction preserves swapped source/target resolution,
target validation, the target-mask fast path, combined strength banding with
saturating subtraction, source and target markers, the complete action score
switch, the class-0C action-14 bonus and the final 100 limit. The native trace
also fixed operand evaluation so dependency calls occur in assembly order.

The action-priority function `0x0043BFAA` adds one differential-verified
function. It preserves the direct-action and relation gates, target validation,
the action-nine/fifteen early returns, condition plus stat comparison, the
complete target-action multiplier table, class-0C doubling, the state-zero and
state-two source markers, the target penalty marker, random jitter, the zero
minimum and the action-seven or action-sixteen target cap.

The action-search function `0x0045AFCA` adds one differential-verified
function. It preserves the global mode gate, action-to-unit resolution in both
the low and `0x200+` selector regimes, movement configuration and nonzero-value
checks, eight-direction neighbor scans, direct and reciprocal reachability, and
the ordered high-selector target matching path. The default dependency path now
implements `0x0045B2A8` range rebuilding and `0x0045B371` selector matching
instead of returning placeholders.

The action-tile-walk group adds four differential-verified functions.
`0x00437A04` writes either the range and visibility maps or the blocked map,
applies the native occupant relationship gates, and returns the low-byte
coordinate state consumed by its callers. `0x00437BFA` and `0x00437C7A` then
expand the four direct and four diagonal directions in native order.
`0x00437CE9` scans the complete map with y outside x and forwards the low bytes
of its three arguments. Thirteen native snapshots verify bounds checks, buffer
offsets, callback order, low-byte arguments, candidate appends, return values,
the full-map sweep and zero-size maps.

The range-expansion function `0x00436586` adds one differential-verified
function. It reproduces all sixteen jump-table shapes in native order, masks the
mode to seven bits, ignores the high mode bit after validation, writes the
center only when flag bit zero is set, resets the secondary candidate list only
for the non-blocked path, and appends the sentinel before scanning. The native
trace proved that a sentinel with no matching target returns the last examined
candidate; an empty list returns `0xFF`. Twenty-one snapshots cover every shape,
the center path, invalid mode, candidate hit and candidate miss.

The adjacent-opponent function `0x00437D59` adds one differential-verified
function. It resolves the `0x48`-byte action record from the object's first
32-bit field, returns zero when marker `0x21` is present, and otherwise checks
the four cardinal coordinates for an occupied unit whose `0x00406710` group
classification differs from the source object. Seven native snapshots compare
the return value and complete dependency order.

The action-path-search function `0x00437E2E` adds one differential-verified
function. It starts from the second coordinate and greedily advances toward the
first through the lowest-cost cardinal neighbor, rejecting equal-or-higher tile
costs and action costs that exceed the remaining byte budget. It preserves the
native adjacent-enemy restriction, destination short circuit, failed-search
area adjustment and reverse direction rotation. Eight native snapshots also
confirm that a failed search advances the path count once more and may expose
the previous path-buffer byte after reversal.

The block-area function `0x00438178` adds one differential-verified function.
It returns immediately below amount nine, writes only a currently zero block-map
cell when the unit's chance byte is not `0xFF` and the target is empty or holds
the acting unit, then stops for classes `0x0F` and `0x10`. The class lookup is
repeated for values at or above `0x0F`, exactly as in the native code. Cardinal
neighbors recurse with ten subtracted above ten and one subtracted otherwise.
Nine native snapshots compare the complete block map and ordered dependency
trace.

The movement-cost function `0x0043F7CF` adds one differential-verified function.
It resolves the unit class through `0x0043B470`, rejects classes at or above
`0x1B`, masks the action to eight bits when selecting from the 0x3C-byte class
row, and always checks marker `0x22` for valid classes. A present marker changes
every value except `0xFF` to one. Eight native snapshots cover the class bounds,
high-bit action masking, unavailable values and marker behavior.

The action-record-state functions add four differential-verified entries.
`0x00407818` maps classes `0x10` and `0x11` to one, class `0x2B` to four, and
otherwise falls back to marker `0x2B`. `0x0043F917` resolves the selected
action record and calls that function while discarding its result. `0x0043F935`
preserves state zero and `0xFF` but stores and returns `0xFF` for every other
value. `0x0043F98E` updates one of six direction-state bytes at offsets
`0x18..0x1D` with the native zero-to-three, exact-three, above-three and
enabled-flag mappings, ignoring indexes above five. Twenty-one native snapshots
compare return values, resulting state, the complete object and ordered
dependency calls.

The action-record-operations functions add four differential-verified entries.
`0x0040727B` adds the class-table first byte to score class seven with `0xFF`
saturation. `0x0043F6CD` and `0x0043F70E` store the smaller of a class-five or
class-six record score and the caller limit at object offsets `0x10` and `0x14`.
`0x0043F74F` returns zero when flag bit two is set, otherwise adjusts the score
by state byte `0x1D`: values zero through two subtract one, three is unchanged
and four or above adds two with saturation. Eighteen native snapshots compare
results, complete object state and every ordered dependency call.
`0x0043F84D` remains covered by the earlier action-chance stat suite.

Six image-context wrappers are also differential-verified. `0x0040B5B3` calls
the palette cleanup routine with the fixed holder `0x00492E08`. The five
functions `0x0040B5FF`, `0x0040B64B`, `0x0040B697`, `0x0040B6E3` and
`0x0040B72F` call the image-list destruction routine with holders
`0x00492E0C`, `0x00492E10`, `0x00492E18`, `0x00492E14` and `0x00492E1C`.
Seven native snapshots compare the exact holder passed through ECX, the ordered
dependency call and the propagated return value, including a zero-result edge.

The nearest-action-candidate lookup `0x0043F040` is differential-verified with
eight native snapshots. It searches the target tile, four expanding cardinal
chains and then the complete map. Coverage includes an occupied target,
class-table rejection, a neighboring candidate, chain expansion, full-map
fallback, row-major distance ties, no candidate and the invalid `0xFFFF`
target. Each snapshot compares the returned output pointer, selected coordinate
and the complete ordered dependency trace.

Thirty-nine fixed cleanup registrations are differential-verified as one suite. Each
function passes one exact callback address to the existing
`0x00481100` exit-registration entry and returns its signed result unchanged.
The set includes the image-context cleanup callbacks plus the static cleanup
registrations for the reachable game subsystems. Seventy-eight native snapshots cover
every wrapper with both a patterned success result and zero, and compare the
callback address, propagated return and complete call trace.

Thirteen fixed lifecycle sequence entries are differential-verified. Each entry
performs exactly two native calls in source order: a subsystem initializer
followed by the registration of that subsystem's exit cleanup. The suite covers
palette, string, surface, window and global-state groups and compares both call
addresses in exact order. These are the public lifecycle entry points around
the individually verified initialization and registration functions.

Six small native forwarders are differential-verified with seventeen
snapshots. `0x0047462C` preserves the effective CD-audio query result.
`0x004351C0` classifies a tile action and maps its result through the native
12-to-16 table. `0x004430E0` and `0x00406760` resolve selected `0x48`-byte
action records before copying their non-digit bytes, including the unsigned
`0x200` bound. `0x00473010` and `0x004730B0` initialize the same object through
`0x00473030` and then install their distinct vtables. The suite compares
effective returns, exact dependency order, record-address arithmetic,
constructor self arguments and preserved object tails.

The direct-sound batch verifies ten functions from `0x0047463F` through
`0x00474A07` across thirty-three native snapshots. The translated path preserves
the stopped-object reset, restart and mode wrappers, active-flag stop,
remembered-loop restart, selector dispatch, `0x1000` enable bit, idle-state
gate, all three filename templates and boundaries, current-directory prefix,
exact playback flags, conditional/reset/loop/repeated modes and six-tick retry
order. The action-panel open-sound default now enters this path and plays
`SE00.WAV`.

Four cursor-lifecycle functions are differential-verified with six native
snapshots. `0x00425FA8` destroys exactly 24 handles from the fixed table at
`0x00497FF0` in ascending order. `0x00425BAF` forwards the current holder to
that loop, while `0x00425BA0` and `0x0041EFAF` supply fixed holders
`0x00497FB0` and `0x00497AA0`. The native differential proved that the effective
return is always 24, not the last `DestroyCursor` result, even when the
intercepted Win32 return values differ.

Thirteen mouse-input functions are differential-verified with seventy native
traces. `0x00426066` and `0x0042608C` guard system cursor visibility with the
tracker visibility word at offset `8`. `0x004260B2` records the identifier,
queried cursor point and packed message coordinates before applying the exact
left and right button transition sequence. `0x00426241` copies a client point,
converts it to screen coordinates and calls `SetCursorPos`; `0x004262E3`
applies the selected cursor-table handle only when the tracker window equals
the active window. `0x004263C5` and `0x004264C1` validate the active and tracker
windows, enforce the inclusive client rectangle and preserve the native
interaction-state priority `1, 2, 5, 6, 3, 4`. `0x004265AE` and `0x004265E0`
fill the fixed 80-by-30 overlay and strided sub-rectangles with native unsigned
loop semantics. `0x0042666A` converts the live cursor through two separate
client-point refreshes, keeps the native unsigned column and row bounds and
reads the selected overlay byte. The suite compares complete tracker and overlay
buffers, returned offsets and every intercepted call in order.
`0x004266ED` and `0x00426728` also verify the fixed `0x960`-byte overlay backup
save, clear and restore sequence, including source/destination direction and
the final hashes of both buffers. `0x0042B81B` verifies the global client
cursor cache, auxiliary-window priority, strict client bounds, the `0x28` versus
`0x38` mode-3 threshold and the resulting cursor-table selection. The delay
entry helpers verify renderer queue-drain order, the doubled global timing
deadline and the exact `1, 2, 5, 6` to left/right interaction mapping used by
the wait loop. The two hold loops also verify send-message order, interruption
before client probing, left-button toggle timing, final tracker state and cursor
restoration to index zero.

The start-dialog flow `0x0041BF67` is differential-verified with seven native
snapshots. It preserves the fixed container extent, byte clear, module and
action-record initialization, window initialization and exact dialog arguments
before exercising all mapped menu selections. The default branch repeats the
dialog, while selection three exits immediately. The suite also covers failed
and successful selection checks, status propagation, the auxiliary-window
cleanup path, status reset and the final end-marker update.

The game-session dialog `0x0045E6B3` is differential-verified with five native
snapshots. It preserves the guarded `0x214`-byte allocation, construction,
global-object publication, allocation-error message, 31-word table clear,
three-argument session initialization, dialog `0xEC`, 15 command lookups,
`0xFF` skips, secondary-state clear and flag-one destruction. The harness models
the native aliasing between the return table and the word at `0x004B5E44` rather
than treating them as disjoint storage.

The game-session constructor `0x0045BE6D` and render-block initializer
`0x004613F3` are differential-verified with seven native snapshots. The suite
fixes every dependency to an ordered callback and compares the complete
`0x300`-byte constructor buffer, the four holder offsets, allocation sizes and
flags, all four failure-message addresses, and every success/failure call
sequence. A direct render-block row compares the complete `0x40`-byte buffer,
including unchanged guard bytes, against the native initializer.

The same isolated dependency suite also verifies the session lifecycle pair
`0x0045C01B` and `0x0045F680`. It compares all four holder offsets and their
release order plus both destruction flag paths.

The session-initialization extension verifies action-icon mapping across 41
action and record-byte cases, plus null, failure and successful owned-handle
closure through all three forwarding layers. Native snapshots compare returned
codes, the exact `CloseHandle` argument trace and the post-call handle value.

The session-ordering extension verifies the stable insertion sort
`0x0045BDC3`, dispatcher `0x0045DE9C`, all six comparators from `0x0045DCEE`
through `0x0045DE58`, rank mapper `0x00407872`, and active-mode refresh
`0x0045F7D0`. Native snapshots compare
both sort directions, the exact comparator call sequence and byte-only
arguments, all mode-to-comparator mappings, high-byte argument masking, the
right-minus-left direction used by five comparators, the globally selected
refresh mode for every valid value and the invalid rejection path, and the
post-call record state. The three action-stat call sites are replaced only for this isolated
comparator test because their original functions are already independently
differential-verified.

The session-image extension verifies `0x00406947`, `0x0043FC48`, `0x00430480`
and `0x0045C119`. Twenty-five unit-action cases cover action mappings and fallback boundaries;
ten record-action rows cover both image-index branches and the byte adjustment clamp. Five tint rows cover
shade clipping, zero pixels and empty dimensions. Five complete session rows
compare image-decode indices, ordered callback traces, copied and tinted image
buffers, object state after pointer normalization, mode changes and the exact
content of the 512-entry unit-word table.

The session-dialog-layout extension verifies `0x0045D350`, `0x0045D37A`,
`0x0045D3A2` and `0x0045D3CC` with eight native snapshots. Found entries
exercise the row-zero and column-one paths; misses verify that the native code
does not preserve `0xFF` but performs the same unsigned division and modulo
before applying the `0x38` and `0x48` grid strides.

The free-position selector `0x00428DAB` is differential-verified with eleven
native snapshots. It preserves the two ordered PRNG draws, the 3x3
direction-4 footprint validation and its retry loop, unsigned 16-bit mode
narrowing, avoidance only for mode one, the 128-record scan and the
`record+0x28` active bit `0x8000`. The vectors cover inactive and active
records, occupied first and final slots, independent X and Y mismatches,
invalid footprints and complete record-buffer equality.

The status-record lifecycle chain adds seven differential-verified functions
with twenty-three native snapshots. The constructor preserves seeded bytes
outside its explicit word and dword writes. The forward, reverse and cleanup
helpers compare exact callback offsets and complete output buffers. The fixed
initializer and destroyer separately compare the `0x2000`-byte record region,
the sentinel object at index `0x80`, and the registered callback address.

The composite-constructor extension verifies `0x0043E340` with one complete
object snapshot. It compares the inherited text-composite initialization, the
`+0x24` text-layout subobject, the final `0x00486710` vtable and the native live
object counter. The trivial-call suite now contains 2,301 snapshots.

The unit-class mapping verifies `0x0043E515` with eight native snapshots. The
vectors cover bytes `0`, `1`, `2`, `3`, `0x7F` and `0xFF` at record offset
`0x0F`, plus unit indices `2` and the final valid index `0x72`. Both probes use
an explicit writable unit-record store, and the native assembly jump table is
the authority for the non-identity mapping `0 -> 1`, `1 or 3 -> 2`, and all
other bytes to `0`. The trivial-call suite now contains 2,309 snapshots.

The unit-record lifecycle group verifies `0x0043E48F` and `0x0043E4BE` in the
common 2,311-snapshot suite. Each vector seeds all `0x102C` bytes with a known
pattern and compares the complete record region after execution, proving the
forward constructor covers all `0x73` records and the reverse destructor leaves
every byte unchanged. The combined `0x0043E480` entry has a separate clean
process vector because it registers an exit callback and therefore depends on
native CRT initialization order. Its snapshot compares the complete record
region and records the exact `0x0043E4BE` callback address passed to the
registration entry.

The object-table lifecycle suite adds eighteen differential-verified functions
with eighteen native snapshots. It models the contiguous writable region from
`0x004A1140` through `0x004B0757` and compares its complete `0xF618`-byte hash
before and after every call. The vectors cover all six constructor ranges at
strides `0x48`, `0x19`, `0x46`, `0x1B`, `0x3C`, and `0x28`, all reverse-range
destructors, the nested `0x0042B4D0` to `0x0042B510` destructor path, and the
six `initialize-and-register` entries. Callback traces preserve the native
constructor and destructor address plus every object offset, while the
registration trace preserves the exact fixed exit callback accepted by
`0x00481100`. The action-record initializer passes `0x0042B4D0` as its fifth
callback so a partially constructed `0x200`-record range is cleaned through
the same path as the native exception unwind; every other range passes the
empty `0x0042B510` cleanup callback.

The small shared-wrapper batch verifies seven additional functions with seven
dedicated native snapshots in the common trivial-call suite. `0x0040FD1A`
preserves the two-call consumption order and low/high 16-bit composition;
`0x0040FDDA` preserves reversed index-one/index-zero packing; and `0x00418C00`
discards the index-zero adjacent-byte result. `0x0042FA20` preserves the
`+0x08` base, `0x18` stride, `12`-record reverse destructor and callback
`0x0042B510`. `0x0042FA40` forwards seven zero arguments to `0x0042FA70`.
`0x00451A07` calls the identity function at offsets `0x44`, `0x46`, `0x54` and
`0x1B86` and returns its receiver. `0x0047B2B0` runs the verified layout
constructor and writes vtable `0x00487678`. The rebuilt common suite passes
all 2,318 native/C++ snapshots with output SHA-256
`bbd9c2b4de05fcb6b09a39cc6083ef6131b21adc7cbf56b2aeaee9044e146ecd`.

The text-layout wrapper batch verifies eight additional functions with ten
dedicated native snapshots in the common trivial-call suite. `0x0041A0C0`
sets bits zero through three of object byte `0x10` in ascending order through
`0x0041A07F`; `0x0041A0F3` clears the same four bits in ascending order through
`0x0041A058`. `0x00472D40` and `0x00472D80` both initialize the verified
text-layout state at `0x0040E250`, then install vtables `0x00487140` and
`0x00487198` respectively with fixed fields `+0x2C=0x01000015` and `+0x34=0`.
`0x0047B3C0` initializes the native base at `0x00462765`, installs vtable
`0x004876F0`, and clears fields `+0x0C` and `+0x10`. `0x00472E90` constructs
the root and `+0x0C` text composite, clears `+0x38`, and installs vtable
`0x00487220`. `0x0041C3F0` initializes native layout state at `0x00463BAD`,
installs vtable `0x00486668`, and copies `+0x28` to `+0x2C` and `+0x30` to
`+0x34`. `0x00407DC4` forwards the low byte of its index plus three `0xFF`
colours to the verified indexed-triplet store. The rebuilt common suite passes
all 2,328 native/C++ snapshots with output SHA-256
`13f5d002a252dbab3389adf6c9f752ac45518a3759d7600d1e72be4f64d0e1b2`.

The global-layout and indexed-copy batch verifies four additional functions
with six native snapshots. `0x0044F9EF` runs the four-offset identity wrapper
`0x00451A07` on the fixed `0x004B4250` object, while `0x004785E5` runs the
verified layout constructor `0x0047B2B0` on fixed object `0x004B6C78` and
preserves its full constructor state plus the global object counter.
`0x0041004D` reads a source pointer from the table at receiver `+0x1C` and
copies it into the supplied destination; `0x00410077` performs the reverse
direction. Both delegate byte movement to the independently verified
`0x004807F0` overlap-safe primitive. Normal and overlapping copies are covered.
The rebuilt common suite passes all 2,340 native/C++ snapshots with output
SHA-256
`2d754814756d1e7f0691875466cb30fbe9b9620de8e98e2c7c95022876ad1e44`.

The LZSS-entry wrapper batch verifies three additional functions. `0x0040BC1A`
adds the unsigned `0x73` bound before decoding from fixed resource state
`0x004AC640`; `0x0041E6E2` forwards arbitrary indices to fixed resource state
`0x004AC538`; and `0x0041C350` forwards a caller-supplied resource and
preserves the decoded-size value returned by `0x0041FC89`. Seventeen LZSS
native snapshots cover the first, last permitted and rejected unit indices,
normal and negative index arithmetic, and the complete ordered read/seek
sequence. The rebuilt LZSS suite passes with output SHA-256
`125c80b351c8daf028ed72608a176a816174d9d46ce7aaec91a112f6c2ce3bfb`.

The packed-selector batch verifies `0x004183F7`. Selector `1` returns the
first consumed word. Selectors `4` and `5` return a dword or NUL-string pointer
only when that word matches, otherwise the native `0x80000000` sentinel. Other
selectors consume a second word on a match or return `0x8000` on a mismatch.
Six snapshots compare the return value, all `0x4000` object bytes and the
advanced byte cursor for every branch.

The action-state and surface-refresh wrapper batch verifies `0x0041A190` and
`0x0041E68F`. The action-state read uses the shared `0xF618`-byte native object
table storage rooted at `0x004A1140`, so lifecycle construction and the
`0x004A1B68 + index * 0x48` lookup observe the same bytes. Three common-suite
vectors cover a nonzero record, a nonzero indexed record and a cleared indexed
record. The surface refresh selects surface zero through `0x0047CAE3`, then
refreshes the complete selected surface rectangle through `0x0047D340`; its
renderer vector verifies the normalized draw-base and platform-call sequence.
The rebuilt common suite passes all 2,343 native/C++ snapshots with output
SHA-256
`d3c8f8482ba8cc5a0a5ed43673a635a0659eb1556a8d09d4a7a5e0d3187625fc`.
The renderer-surface suite passes all 14 snapshots with output SHA-256
`47a0716fb868b1dd053cee4175f137eb5d5aefe0a3b5bc89ec24af3d2166f031`.

The unit-and-condition lookup batch verifies `0x00477ADC` and `0x00407907`.
`0x00477ADC` short-circuits unless global mode byte `0x004AC63C` equals three,
then scans all `0x73` records at `0x004B2C50` in unsigned byte-index order. It
skips records whose `+0x0C` byte is zero, compares the full first dword with the
low 12-bit masked identifier word, and returns the first matching byte index or
`0xFF`. Five snapshots cover the mode gate, an inactive first record followed
by an active match, first-match precedence, unit `0x72`, identifier masking and
a full-dword mismatch.

`0x00407907` treats a condition index of `0xFF` as immediately true and maps the
condition's `+0x11` state byte into bands `0..3`. Band three returns false; band
two accepts an absent `+0x17` tag or compares it with the mapped owner class;
bands zero and one select a byte from the class entry at
`0x004ABFA0 + owner[0x2B] * 0x1B` using the condition state byte plus nine. Seven
snapshots cover the short-circuit, rejection, tag match/mismatch/absence and
both class-table lookup bands. The rebuilt common suite passes all 2,355
native/C++ snapshots with output SHA-256
`c9ddcd8d3c43eb3ac6d3af3ad950ab8b0b980561b68265cb1bdd63098fa9bd5e`.

The coordinate and unit lookup batch verifies `0x0044FA7E`, `0x00456079`
and `0x004072BD`. `0x0044FA7E` reads camera fields `+4` and `+8` from the
fixed object at `0x004B4250`, performs signed `idiv 0x30` with truncation
toward zero, adds `0x38` to Y and preserves 32-bit wraparound; its differential
probe records X from `EAX` and Y from `EDX`. `0x00456079` scans all `0x73`
records at `0x004B2C50` with stride `0x24`, requires a nonzero `+0x0C`
configuration byte and compares the complete leading identity dword, returning
the first match or `0xFFFFFFFF`. `0x004072BD` calls the recovered score routine
through both original callback slots, applying the verified low-byte floor of
ten. The rebuilt common suite passes all 2,367 native/C++ snapshots with output
SHA-256
`c967730abfb9976d1d24e7db75bd032d212776bb49ac1d085d1fe74e8eead9a7`.

The map-coordinate and configured-unit follow-up batch verifies additional
`0x0044FA1F`, `0x0045602B` and `0x00453840`. `0x0044FA1F` subtracts the
signed camera fields divided by `0x30` from each byte coordinate and writes the
wrapped byte pair through the caller's output pointer. `0x0045602B` resolves
the identity held at label `0x735`, requires configuration kind two and a
nonzero `+0x10` value in the first matching active record, and returns the
original identity or `0x0000FFFF`. `0x00453840` bounds-checks byte coordinates
against map dimensions `0x004B422C` and `0x004B422D`, computes the native
row-major cell offset, resolves it through the real `0x004AF4A8` container and
stores byte one. Fifteen snapshots cover camera divisors and negative wrapping,
record rejection and inactive-record skipping, valid width and height, X/Y
rejection, corners and high-byte argument truncation. The rebuilt common suite
passes all 2,382 native/C++ snapshots with output SHA-256
`cfbed098befa3234bb867d9b4c1ef32ffcec36d6c962b0810f52d9b4d0e8d598`.

The action-value routine `0x0043C548` is now differential-verified. It selects
the receiver's `0x48`-byte action record from the first dword, dispatches on the
low action-code byte, and preserves each native value path: score ceiling minus
receiver `+0x10`, attack stat divided by ten plus `0x28`, attack stat halved
plus `0x46`, or condition byte `+0x0E`. The attack and policy paths apply the
own-quality versus random-200 check and add random six plus five when accepted.
The final ceiling uses `0x0040724A` and receiver `+0x14` for codes `0x2C` and
`0x2D`, otherwise `0x0040721B` and receiver `+0x10`, with native unsigned
comparison and wrapping subtraction. Twelve vectors cover accepted and rejected
random rolls, explicit final-adjustment suppression, ceiling clipping and
wraparound, every dispatch class, the default branch and action-code low-byte
truncation. The rebuilt common suite passes all 2,394 native/C++ snapshots with
output SHA-256
`57e08a9ae6c6a1e0f3307dd604b00152c4a9f58eed3a002c12896a15396a2e97`.

The action-availability routine `0x0043C738` is differential-verified. It reads
the unit's action index through `0x0045F670`, resolves the `0x48`-byte record
and preserves both branches. A nonzero branch returns `100` when marker `0x14`
is present, otherwise selector-four value from `0x0041DEF0`. The zero branch
reads selector four, returns `10` above `50`, and otherwise reads selector four
a second time before passing `0x3C` and that value to the verified saturating
subtractor `0x0047FAD0`. Nine vectors cover marker presence and absence,
selector passthrough, the `50/51` boundary, zero and saturated subtraction,
different first and second selector reads, and a `0x100` branch argument that
must still select the nonzero path. The rebuilt common suite passes all 2,403
native/C++ snapshots with output SHA-256
`de63d1b3425f1f8add7a2e7646e9b25e7a05149a798eac4b661b078bc78f529e`.

The action-dispatch routine `0x0043C7D6` is differential-verified. It requires
configuration type `2`, then preserves the native special-action short circuit:
when unit byte `+0x1E` is nonzero and `0x0043D108` returns nonzero, it emits
command `0x9E` and returns without querying availability. Otherwise it resolves
action availability with branch one and evaluates mask bits `2`, `4`, `8` and
`0x10`, emitting commands `0x82`, `0x84`, `0x88` and `0x90` with the native
probability checks. The command-`0x88` path calls the verified saturating
subtractor with `(availability, 15)`, clamps a result below ten to a threshold
of ten, and calls the subtractor a second time when the first result is at least
ten. Fourteen vectors cover configuration rejection, special-action disabled,
zero and present results, all command masks, accepted and rejected probability
rolls, availability `100`, and one- versus two-subtraction thresholds. The
rebuilt common suite passes all 2,417 native/C++ snapshots with output SHA-256
`d8612ba1eb5a0591a0b66c6e99fc5690dd47970ff00506b97016fcd79f245eaa`.

The action-slot routine `0x0043C975` is differential-verified. After the
configuration-type check it reads availability with branches zero and one, then
processes the six slot bytes at unit offsets `0x18..0x1D` in ascending order.
States zero and one increment; state two emits command three in its group only
when the high-availability roll succeeds; state three is unchanged; state four
uses the low-availability roll; and every state at least five decrements. Nine
vectors cover configuration rejection, uniform states zero through four,
accepted and rejected rolls, a mixed sequence that interleaves the high and low
rolls, and descending wraparound states. Full-object snapshots verify every slot
byte as well as call order. The rebuilt common suite passes all 2,426 native/C++
snapshots with output SHA-256
`304f995085405c1d9b0126530c7743f6c0794580f908c5d7bff5941e27862755`.

The action-command routine `0x0045AA5C` is differential-verified. Identities
above `0x200` return immediately; otherwise the routine resolves the unit index
through `0x0043E4D6`, rejects the `0xFF` sentinel, and requires configuration
byte `+0x0C` to be two. With preparation requested, commands zero through six
reach the prepare callback before mutation. Commands zero through five store
the supplied byte into unit slots `+0x18..+0x1D`; command six sets mask bits
when bit `0x80` is clear and clears them otherwise; commands seven and eight
subtract the requested byte from the selected axis value with signed ordering
and a minimum of one, then apply that unsigned limit through `0x0043F6CD` or
`0x0043F70E`. The routine always refreshes the resolved record and publishes
the result of `0x0045F670` through `0x00479A01` after reaching the mutation
path. Seventeen vectors cover the identity and configuration guards, missing
unit, all six slots, preparation order, set and clear masks, both less-than and
greater-than boundaries on both axes, and an unknown command. Full native/C++
snapshots compare the complete unit-record region and callback trace. The
common suite passes all 2,443 snapshots with output SHA-256
`93fe3332c79540167b165cb505de47bd630aa733a0a6a850ffc1f704c7044a21`.

The action-area routine `0x0045ADE5` is differential-verified. Its outer Y and
inner X counters are byte-width loops whose zero-extended values are compared
with the inclusive end coordinates, preserving native wrapping behavior. Each
cell is passed to the verified occupant lookup `0x00435884`; `0xFF` is skipped,
and the selected unit record must have configuration type two. Record byte
`+0x05` is read through `0x0043FC1A`, which maps values above three to zero.
Groups zero through three require exact equality, group four accepts zero and
one, group five accepts two and three, group six accepts all configured units,
and every other group rejects. A match reads the unit identity through
`0x0045F670` and invokes `0x0045AA5C` with the requested command and value plus
preparation flag one. Thirteen vectors cover empty X and Y ranges, every cell
returning the sentinel, configuration rejection, all valid action groups,
invalid groups, command/value forwarding and a mixed 2x2 pattern that records
the complete X-inner/Y-outer callback order. The common suite passes all 2,456
snapshots with output SHA-256
`7980ac7f15cdbd41d20512410a9847724bca2aaebba97e207a641c75fc473c43`.

The packed action-command dispatcher `0x004150E7` is differential-verified.
It consumes the record through the real native packed-selector parser in fixed
order, preserves the native short truncations and rejected-selector cursor
positions, and gates the full command sequence on global status. Type zero
special targets and every area command use the fixed `0x004B5DF0` receiver;
type one resolves a configured unit identity; type two normalizes group
`0xFFFF` to six. Direct commands call prepare flag one followed by the native
post-update dependency, while area commands traverse every cell. Eleven vectors
cover parse rejection, global rejection, configured and special targets,
direct and area sequences, byte truncation and the non-special `0x403`
boundary. The common suite passes all 2,481 snapshots with output SHA-256
`071f2a7cedeaa7ad299948b7d0634c067bdec71bcb87bb4950e13750647a2dfc`.

The eight packed action handlers are differential-verified as a batch. Selector
`0x22` stores fixed-state byte `+0x04`, selector `0x47` stores byte `+0x11`,
and selector `0x37` resets status objects and stores byte `+0x07`. Mode-gated
storage and its two wrappers write fixed-state byte `+0x01`, not the parser
byte at `+0x04`. The indexed clear visits all `0x100` dwords through
`0x004184D1`. Delay and reset calls are captured separately so their side
effects and short-return sentinels are compared without executing a real wait
or mutating global status state. Fourteen vectors cover success and rejection
paths for each parser, both mode branches, both wrappers, the full indexed
clear and delay/reset call traces.

The window-image object constructor `0x00463322` is differential-verified. It
delegates to the base constructor, clears both image fields at `+0x0C/+0x10`,
installs vtable `0x00486F10` and returns its receiver; the common suite compares
the complete object buffer and incremented global object count.

The action-identity table builder `0x0047980D` is differential-verified. It
clears all 512 native dwords to `0xFFFFFFFF`, scans exactly 0x73 unit records,
requires configuration kind two, and applies the mode-three status split at
byte `+0x04`: nonzero selectors retain values below `0x23`, while selector zero
retains the complementary values. Each matching identity from `0x0045F670` is
inserted with the native unsigned ascending order, including high-bit dwords.
Six vectors cover an empty table, below and above filtering, the exact `0x23`
boundary, mixed configuration rejection, complementary selection and unsigned
ordering. The common suite passes all 2,488 snapshots with output SHA-256
`8c8009a9a98302aba4e85028bc05fc67ad1002af68a12066414f36aa1a3d8006`.

The action-equipment panel path is differential-verified as a batch of three
functions. `0x00478615` performs the native control-`0x521` existence gate;
`0x004658C0` preserves the initialize-versus-`WM 0x1009` split, the selected
action lookup, all 68 equipment slots and their class/level acceptance, then
calls layout refresh before row-zero selection. The helper `0x00409580` reads
the class-indexed byte at slot offset `+0x11`. Nine native snapshots compare all
reachable branch and boundary effects with output SHA-256
`550141d179eda041cb445f16d82542bbf9657aac3361aa9dec199554bca00164`.

The action-summary panel adds two differential-verified functions.
`0x00476987` gates on control `0x566`, resolves the unit before calculating its
score, chooses integer display for team groups below four, and otherwise
formats `score + 2 ( +2 )`. When summary mode is zero it calls `0x00476A79`,
which redraws controls `0x566` through `0x56A` with null rectangle, null region
and `RDW_INVALIDATE`. Nine native snapshots pass with output SHA-256
`e27ae578e79ee8f541412cd9d3a90faea36efb1d6fb750d51784da94ae17dcde`.

The action-detail rows are differential-verified through `0x00476EAB`.
Control `0x56F` gates the entire refresh. Each row then follows its native
missing or present branch, including the repeated entry/value reads, the two
gauge `RDW_INVALIDATE`/show pairs, the generated stat text, and the final
color-object update. Ten native snapshots cover gate failure, all-missing,
all-present, each mixed and per-row missing case, zero/max values and the last
valid unit indexes. Output SHA-256 is
`9229b5cc671d0878be4980352c6863eae8792b631cfe3af793ab4c9e4ba57b8d`.

The startup resource helpers are differential-verified with thirteen native
snapshots. `0x0042BAC8` and `0x0042BBC0` preserve the fixed ten-holder
allocation order, sizes, modes and failure-message pointers. `0x0042BC2B`
preserves the MMAP, FACE and IMSG binding receivers and resource names.
`0x0042BF1E` and `0x0042BF54` preserve the status bit `0x0200` gate and exact
audio-control arguments. `0x0042B941` preserves the scene-result branch into
`0x0042BF8A` followed by the unconditional mode-one runtime shutdown. Output
SHA-256 is
`a3b4ebcd68b3ab5567b0301862a81d71ad3579788f008fceb8b0504a85423b7b`.

The startup attract loop `0x0042BF8A` and title preparation `0x0042C0A2` are
differential-verified with thirteen native snapshots. The loop suite covers
both dialog exits, inactive-loop exit, the start-menu input path, active-window
publication and the title transition through preparation and presentation.
The title suite covers the fixed menu/audio teardown order, temporary scene
context lifetime, LOGO resource and sequence setup, startup and title drawing,
input flushing, deadline wait, title-scene result preservation and cleanup.
Output SHA-256 values are
`71c8dd51ed6390670c2d960453f2e3e20aff17a666153f51f50dad4a5aa68413` and
`09ae1d990d8d4a1a5611034c7181785a9ce152ffa6504da4164809e76a7e374c`.

The title text path `0x0042F114`, `0x0042F190`, `0x0042F422` and `0x0042F890`
is differential-verified with twenty-two snapshots. The suite compares the
complete 0x200-byte fixed title buffer after ASCII and two-byte literals, exact
and padded `%s`, `%u` and `%w` conversions, invalid-width fallback, the native
variadic stack-address forwarder and the complete 0x134-byte title-list object.
The list cases cover twelve-record construction, empty and multiple-string
tables, byte-width selection, minimum-width clamping, row limiting and fixed
data copying. Output SHA-256 is
`14a471254edc77a55a71a36f4f7123ab77678d120dbba4e5ab25cb4d382ffa4b`.

The title menu path adds differential verification for `0x0042F433`, together
with the existing action pair `0x0042F699` and `0x0042F754`, across twenty
native snapshots. The render suite covers the default and editor-window center,
the native ceil(length/2) width, all three remainder-specific left insets, row
rounding, the 0x30-pixel row geometry, text configuration, draw order, action
byte delay and dialog-pop sequence. The menu action suite compares argument
formatting, cursor quiescence, all three menu modes, result preservation and
the posted click. The exit suite compares the fixed availability gate,
teardown order, absolute receivers, text configuration and mode-specific audio
selection. Output SHA-256 is
`ce19954dc61629f013e7f3e8ee6b5b254c5572c7968801052d7a70b2237a5f6a`.

The title-list row path adds differential verification for `0x00473C61`,
`0x00473E33`, `0x004740E5`, `0x004741DF` and `0x00474237` across twenty-two
native snapshots. The suite compares the complete ordered draw and interaction
traces for centered and left-aligned text, disabled coloring, empty text, fixed
and variable row origins, row initialization, first-action termination,
non-zero state aggregation, in-row and flag-forced clicks, disabled rows,
non-click input, release inside and outside the row, exclusive right/bottom
edges and signed origins. Output SHA-256 is
`461355668be3ca8b4c87f09930a11f2632f7d58629b47d6686b456c0d676ec5d`.

The title-string dialog `0x0042E4B9` is differential-verified with nine native
snapshots. The suite compares string-table scanning, byte-width and row
clamping, zero-row and empty-list paths, 0x30-aligned dialog geometry, plain
and captured backgrounds, the five-field scrollbar state, initial thumb
refresh, manual text layout, hover capture/fill, overflow-free and outside
scrollbar clicks, scrollbar drag redraw with format `0x0048C834`, ignored
cancel handling, selected-byte writeback, teardown order and the final absolute
row return.
Output SHA-256 is
`aac87f03ebf950b6732a2d6cddad7ac3f509548b09b9f8078687a89b6bb1cbd3`.

The scene group record path `0x00401C88` and wrapper `0x00401E3C` is
differential-verified with fourteen native snapshots. The suite compares the
complete `0xFE0`-byte scene buffer, return byte, tile-origin input, screen-extent
query order and all centered record coordinates passed to `0x004019A4`.
Coverage includes the `0xFF` terminator, negative and wrapped X coordinates,
exclusive width/height bounds, rejected-entry compaction, immediate termination
at exactly `0x74` total records, continuation when the total would be `0x75`,
low-byte request-count truncation and wrapper ID truncation. Output SHA-256 is
`100295a93848f0d11c6ea6f368247eae68dac447b1b06f54f3989ff49422d885`.

The scene layer presentation path adds three differential-verified functions.
`0x0040205E` preserves fixed-sound stop/restart arguments. `0x0040208B`
preserves surface selection, move-all short-circuiting, descending record order,
collision filtering, capture-only suppression, wrapped descriptor-relative
positions and frame lifetime. `0x00402221` preserves the low-byte record index,
translated position, scene dimensions and allocation pointer for capture.
Thirteen native snapshots compare the complete scene buffer, return dword and
ordered dependency trace with output SHA-256
`e780dc2837cd8c4ef680dcf7b4c7bec39a66f2d8d60de01e7d80c5a13fa32b0a`.

The scene record renderer `0x0040227F` is differential-verified with six native
snapshots. The suite compares the complete scene buffer and ordered dependency
trace for the combined layered path, blended selector path, blended overlay path
and plain framed two-pass path. It also covers the exclusive `0x28` overlay-table
cutoff, low-byte layer and record indexes, signed dimensions/positions and the
native `0xFF` variant byte. Output SHA-256 is
`6e64e520c103b8f0b045c66c79d6975396819ee89d1db5958647e6701eda71b8`.

The item-label formatter `0x00461EF3` is differential-verified with six native
snapshots. The suite covers missing index `0xFF`, early-state record rejection,
masked category selection, the bounded quantity buffer and the one-argument
zero-quantity plus `0xFF` and numeric two-argument format paths. The visible
item-detail refresh now reaches this formatter through its real cdecl address.
The quantity selector `0x004621BB` is differential-verified with seventy
native vectors. It covers the complete assembly category switch through
`0x3A`, both unlisted categories, early/late byte selection, selector masking,
wrapped negative indexes, null output and every quantity text/number branch.
The item-list rebuild `0x0047072D` is differential-verified with fifteen native
vectors. It covers all 104 record probes, empty and full row sets, visible-row
counts below the created-row count, zero and normal measurements, oversized
non-client rectangles, signed odd centering and wrapped 32-bit multiplication
and addition. The trace compares every row ordinal and item index, scroll reset,
client-in-parent query, parent lookup and final `MoveWindow` arguments.
The combined window-item layout suite passes 132 snapshots with output SHA-256
`21cd99cd1e9137990ca81387acde0d9e9f2cf0fdcbaafb4925bff350f489efa9`.

The CD-audio state chain adds three differential-verified functions.
`0x004743E1` preserves initialization failure, drive-count storage, fixed-name
open retries and the assembly-exact `retry == 1` condition. `0x00474458`
preserves sign-extended drive-letter rejection, same-track short-circuiting,
stop-before-play ordering and publication of the remembered track only after
successful playback. `0x004745B1` preserves the exclusive `0x16` cutoff,
low-byte configuration storage, status-word read and the `0x2000` playback gate
while discarding the nested play result. Thirty-one native snapshots compare the
full holder buffer, ordered dependency trace and all return values. Output
SHA-256 is `85036b2287f9226feb0bdc996a45e1ed169d74037a8bdcf61d954873eeca4da6`.

The dialog-owner chain adds three differential-verified functions.
`0x00462904` reads the global tracker map and returns the verified linked-list
value or zero. `0x0046E7E6` calls virtual slot three through the tracked
object's first vtable word and retains it only for the exact `0x00486A98`
class-string pointer. `0x0047774E` walks only through parents whose
`GetWindowLongA(-16)` result contains `0x40000000`, then returns one exactly
when the terminal window has no dialog owner. Ten native snapshots cover direct
and parent ownership, missing keys, correct and incorrect class names, empty
maps and a null parent. Output SHA-256 is
`222aeeea7a6e689a551a4c266731be0b8e24cc1101ad96452f1e1892886478ac`.

The styled-text renderer `0x0046146F` is differential-verified with sixteen
native snapshots. The suite compares mode one through nine texture and colour
selection, default render-block fields, proportional upper and primary bands,
null-text formatting in modes five, eight, nine and the generic path, the fixed
GB2312 nine-point font, all three clipped `DrawTextA` passes, restored clipping,
font and background mode, deletion order and the final surface-destruction
marker. Output SHA-256 is
`2ecc7785b943d07e72a283555f9c456534e3b805d47353a8f8a20a4f17c8ff7d`.

The window-hover renderer pair `0x004775C6` and `0x00477697` is
differential-verified with eleven native snapshots. The suite preserves the
actual four-stack-argument convention of `0x004775C6` including its unused
leading argument, the selected and default border branches, system colours 13
and 14, controls `0x56F`/`0x572`/`0x575` and `0x58E`/`0x58F`, low-byte hover
matching, global record selection through the `0x4B6CF0` index table, `0x48`
record stride, the complete `0x26` render block and client rectangle. Output
SHA-256 is
`747910e6e8e59220d64776186466817aca1695a29811bd2a6a87cbd92ea1083e`.

## `select_settings_tab`

Native address: `0x004790DA`

The settings-tab selector is differential-verified with six snapshots. It
preserves the global selected index at `0x0048E9A8`, hides the previous page
with `ShowWindow` command zero, plays direct-sound event zero only when the
requested and selected pages differ and the previous page is visible, treats
request `-1` as page zero, shows the requested page with command five and
publishes the normalized index. Coverage includes first selection, same-page
selection, visible and hidden page changes, `-1` normalization and a hidden
same-page request. Output SHA-256 is
`3e8909926acd00c7e4a7a719cf1415df372670b16249992a0fae38e68a469e82`.

## `initialize_settings_window`

Native address: `0x00478F7B`

The settings-window initializer is differential-verified with four native
snapshots. It preserves the shipped `thiscall` receiver and `ret 4` boundary,
the lazy low-bit initialization of flag `0x004B6BBC`, construction of fixed
text object `0x004B6CC8`, exit callback `0x00479155`, tracker installation on
control `0x405` and instance lookup through `GetWindowLongA(window, -6)`.

For each of the five pages it copies the native GBK tab text, sends
`TCM_INSERTITEM` control message `0x1307` with an insertion flag of one,
resolves the parent control again and calls `CreateDialogParamA` with resource
IDs `0x00B2`, `0x00B3`, `0x00C8`, `0x00CD`, `0x011C` and procedures
`0x00476ADF`, `0x00477794`, `0x00478641`, `0x00478553`, `0x004782E6` in that
order. It then invokes the verified tab selector with global `0x0048E9A8`,
sends `TCM_SETCURSEL` message `0x130C` to control `0x405` of fixed dialog
`0x004B6A90`, and refreshes the action panel. Coverage includes zero and
nonzero preserved flag bits, first-entry and warm paths, `-1` and normal
selected pages, all five strings, and the complete ordered dependency trace.
Output SHA-256 is
`6248fe55604e6c8cddb1af22c891409f8cf90f5696f3cce26a0dcd6d25f6487f`.

## `settings_summary_window_476adf`

Native addresses: `0x00476ADF`, `0x00476B85`

The summary dialog procedure and its selected-button renderer are
differential-verified together with eleven native snapshots. The procedure
preserves its stdcall `ret 16` boundary and exact message dispatch: `WM_PAINT`
refreshes the action record selected through the `0x4B7504` index and
`0x4B6CF0` table, `WM_CTLCOLOR` calls the verified default border with mode one,
`WM_CTLCOLORSTATIC` calls the verified styled border and then the button
renderer, and all paths return zero.

The renderer resolves the identity-selected unit and reads the native action
value order `0x00407126`, `0x00407188`, `0x00407157`, `0x004071B9`,
`0x004071EA`, followed by unit fields `0x0041DF90`, `0x0041DFD0`,
`0x0041DFB0`, `0x0041DFF0`, `0x0041E010` and unit values `0x0043F4FE`,
`0x0043F5E3`, `0x0043F595`, `0x0043F631`, `0x0043F67F`. It matches controls
`0x566` through `0x56A`, chooses render mode eight for status at least four,
mode six with a zero unit value for status three, and mode seven with the exact
action/unit value swap below three. It then initializes the `0x26` render block,
queries the client rectangle, configures the selected pair with limit 400 and
renders null text. Coverage includes all four dispatch outcomes, all five
controls, every status branch, an unmatched control and a missing unit. Output
SHA-256 is
`dcb313ce622be943d725963a463c635de2d88037d9b170321f3dad5d004bc603`.

## `settings_dialog_479164`

Native addresses: `0x00479164`, `0x004794A2`

The secondary settings dialog and its three status-button renderer are
differential-verified with twenty-seven native snapshots. The procedure
preserves the shipped stdcall `ret 16` boundary and always returns zero. It
forwards draw-item and owner-draw messages, hides and unparents popup window
`0x004B5FD0` on destroy, initializes from the action record selected through
`0x004B7504` and `0x004B6CF0`, and handles tab Notify code `0xFFFFFDD9` by
sending `TCM_GETCURSEL` `0x130B` before selecting the returned page.

Command `0x403` decrements the selected index with unsigned saturation,
refreshes into the current dialog and redraws controls `0x560`, `0x564` and
`0x565`. Commands one and two hide the dialog. Command `0x404` advances with
the signed limit `0x200`, rejects a table entry at least `0x200`, and refreshes
into global window `0x004B7508`. Only `WM_SYSCOMMAND` value `0xF120` sends
message six with wParam one to windows `0x004B5FD8` and `0x004B6A68`. The
remaining paths invoke child reparenting, both colour borders, repaint and the
renderer in their exact native order.

The renderer resolves the unit before reading action scores, preserves the
repeated score calls, switches modes one and three to two and four from unit
bits `0x10` and `0x04`, and replaces the first two values from unit fields
`0x10` and `0x14`. It matches controls `0x560`, `0x564` and `0x565`, initializes
the `0x26`-byte render block, obtains the client rectangle, configures the
selected value with the repeated secondary value, and renders modes one, three
or five. Coverage includes every procedure branch, all three controls, both
mode switches, an unmatched control and unit index `0xFF`. Output SHA-256 is
`85f6fd35a00e5e01cdda50e9418c2887e9c061ee21721d539964c18e3154b833`.

## `settings_sort_479da1`

Native address: `0x00479DA1`

The settings list-view spacing helper preserves the shipped thiscall `ret 4`
boundary. It reads the caller table dword at the requested index, selects one of
eleven fixed item-parameter pointers, sends `LVM_GETITEMSPACING` message
`0x1011` to the window stored at object offset `0x10`, and adds the mode-specific
return adjustment. Kinds zero through two and six through ten adjust by `0x0C`;
kinds three through five adjust by `0x0A`. Kind ten reads the caller parameter
from global `0x00486B28`. Every out-of-range kind returns zero without sending a
message.

## `settings_sort_479f91`

Native address: `0x00479F91`

The action-record comparison callback preserves the shipped stack boundary
`(left, right, mode)` with `ret 0x0C`; ECX is saved by the native frame but does
not affect the result. It resolves the left unit before the right unit and then
dispatches all eleven sort modes. The implementation explicitly preserves the
assembly call order for identity lookup, 8-bit rank and record-byte extraction,
unit fields `0x10` and `0x14`, and wrapped 32-bit subtraction. Modes four through
ten use the native 500/250-limited action scores or five unit-stat callbacks
when either resolved unit index is `0xFF`. Coverage includes all modes, both
missing-unit branches for each fallback mode, arithmetic wraparound, an invalid
spacing kind and an invalid comparison mode. Combined with spacing, the suite
passes all thirty-one snapshots with output SHA-256
`d19f9eac20dcc725a58658af5c2ee031034b49bf2a3dd27d900872d7a7a00c06`.

## `suspend_resume_47bd26`

Native address: `0x0047BD26`

The suspend wrapper preserves the shipped no-argument cdecl boundary. It pauses
MCI playback, pauses the CD player through fixed holder `0x004B69B8`, stops the
active direct sound through fixed state `0x004B69B0`, and then reads and rewrites
fixed layout object `0x004B4250` fields `0x14` and `0x18` through the native
getter-before-setter accessors.

## `suspend_resume_47bd9d`

Native address: `0x0047BD9D`

The resume wrapper preserves the shipped no-argument cdecl boundary. It reads
and rewrites fixed layout fields `0x1C` and `0x20`, then resumes direct sound,
CD audio and MCI playback in that exact order. Four native snapshots cover
normal and boundary field values for both wrappers while checking the complete
ordered dependency trace. Output SHA-256 is
`bf271e12749305a002de0f5e3b4c136d0c5b2425242a1bb2b11719722260be1b`.

## `startup_splash_41ecf8`

Native address: `0x0041ECF8`

The offset renderer preserves the shipped cdecl argument order. It adds the
caller offset to every rectangle edge with 32-bit wraparound, configures
secondary surface state four with only the low byte of the surface mode, and
draws through `0x0041E9B4` using native signed half-width division, the full
signed width, the original text and the first text flag with both trailing
render arguments set to zero.

## `startup_splash_40b940`

Native address: `0x0040B940`

The startup splash sequence ignores selectors above the low-byte range zero
through four. It queries fixed surface field `0x10C`, conditionally invokes the
two verified compact-text operations, installs text state four with zero shadow
and tail color, shifts the game-window client rectangle top by `0x28`, and then
renders two phases. The first phase uses fixed image addresses `0x0048B204`,
`0x0048B20C`, `0x0048B214`, `0x0048B21C` and `0x0048B224`; the second uses the
caller text. Each phase retains the exact refresh, `2`/`0x18`, `1`/`0x15`,
color `0x12`, direct draw, palette restore and deadline order, followed by the
native `0x14` or `0x28` delay and fade. Fourteen snapshots check both functions
with output SHA-256
`0e148dd05ea4dd2dceb2b7dedf471dae1efe837e3f2768c1cc9385caa0350c1b`.

## `startup_text_render_41e9b4`

Native address: `0x0041E9B4`

The startup text renderer preserves the shipped seven-argument cdecl boundary.
It falls back to the exact native `_strlen` implementation only when the signed
length is at most zero, obtains the fixed game window DC and a compatible DC,
creates the GB2312 font with height `-arg3`, width `arg2`, weight `700`,
charset `0x86` and output precision four, measures the text and creates a
one-bit DIB whose width is rounded up to a multiple of 32 with signed wrapping.

The 0x30-byte bitmap-info block is allocated under the native heap-lock
transition. The implementation preserves all bytes outside the six written RGB
components, reverses complete rows through `0x0041ED5C`, and draws through
`0x0047E382`. A nonzero top-left flag always wins; otherwise the vertical center
is used and a nonzero center flag also centers X. Both failure paths preserve
their distinct cleanup and error ordering. Fourteen snapshots cover arithmetic,
failure, cleanup and draw-mode boundaries with output SHA-256
`c94d7ac1ce32359a60d665c7dba1297efc54f1e20ca4c057e1538a3ce7b91083`.

## `startup_frame_render_41e8ba`

Native address: `0x0041E8BA`

The fixed startup-image drawer preserves the shipped three-argument cdecl
boundary. It selects surface zero and passes the caller bitmap to
`0x0047E09B` with the fixed width `0x40` and height `0x50`; caller X and Y are
forwarded unchanged, including values with the high bit set.

## `startup_frame_render_41e8e1`

Native address: `0x0041E8E1`

The cached startup-image selector reduces every value above `0xE3` modulo
`0xE4`. It tests fixed cache A `0x0048BAD8` before cache B `0x0048BADC`; an A
hit sets side state `0x00497A74` to one, while a B hit selects buffer
`0x004AAB98` and clears the side. On a cache miss, a zero side decodes selector
zero into buffer `0x004AD0A8`, stores it in cache A and sets the side; a nonzero
side decodes into cache B and clears the side. The selected buffer is then
drawn through `0x0041E8BA`.

## `startup_frame_render_41e61f`

Native address: `0x0041E61F`

The rectangle-capture wrapper preserves the five-argument cdecl order. It sets
selected surface mode seven before forwarding the signed X and height, unsigned
width and destination pointer to `0x0047E251`.

## `startup_frame_render_41e64a`

Native address: `0x0041E64A`

The configured-bitmap drawer preserves the six-argument cdecl order. It selects
surface zero, sets mode seven, configures the selected primary surface through
`0x0047D1F1` with the caller color as state and both color arguments zero, then
forwards the rectangle and bitmap to `0x0047E09B`. Twelve native snapshots cover
all four functions, including wrapped coordinates, selector `0xE4` and
`0xFFFFFFFF`, A/B hits, both miss directions and high-bit colors. Output SHA-256
is `a6d7dafb5bb2c2bc40dbcdc5b4393420257dc50b4b56da7f7dbac76e3adeee9f`.

## `startup_ui_callbacks_41eec0`

Native address: `0x0041EEC0`

The action-record name lookup preserves the shipped one-argument cdecl
boundary. It visits the complete fixed table of `0x200` records at
`0x004A1B68`, with stride `0x48`, and compares the caller text against the
zero-terminated string at record offset eight through `0x0047FCC3`. The first
equal comparison returns its unsigned index; exhausting the table returns
`0xFFFF`.

## `startup_ui_callbacks_41efbe`

Native address: `0x0041EFBE`

The AVI mouse-hook procedure preserves the shipped three-argument stdcall
boundary and `ret 0x0C`. Negative hook codes skip all hook logic. For
nonnegative codes it reads the first two dwords of the hook information and
tests the second dword against `0x201`, matching the original instruction
sequence even though this is not the conventional Windows mouse-message field.

When continuation is disabled, it sends MCI command `0x806` with flags `1`,
the low word of `0x004B6A68`, and a twelve-byte parameter block whose first
word is that window and whose remaining words are zero. When continuation is
enabled, equality between the first hook dword and fixed global `0x00497A9C`
stores one at `0x00497A90`. Every path forwards the original hook, code, WPARAM
and information pointer to `CallNextHookEx` and returns its result.

## `startup_unit_gallery_41e6f9`

Native address: `0x0041E6F9`

The unit-gallery loop draws `0xE4` resources in a six-column by four-row grid
starting at `(0x30,0x60)` with `0x70` strides. For each frame it decodes into
the fixed `0x004AD0A8` image, draws the fixed `0x40` by `0x50` image, moves the
text cursor to `(X / 8, Y - 0x14)`, enables shadow rendering, selects color
`0x12` and tail `0x18`, formats entries zero through seven through
`0x0048B6C0`, and formats later entries through `0x0048B6C8` with the index
minus seven.

The loop releases its frame lock before each wait. A wait result of two exits;
otherwise the outer gallery repeats, while frame `0xE4` restores the saved
cursor and returns directly. The original reads `[ebp-0x10]` without writing
it, so the readable interface represents that undefined saved-cursor slot as an
explicit injectable value and records only the setter call for differential
comparison. Two snapshots cover the complete 228-frame gallery and the early
wait-result-two exit with output SHA-256
`c070818a2da1d8bc8af61f7a78b33687a21790121ea4e3c92dc944f97d03f2ee`.

## `reset_map_grid_state`

Native address: `0x004297CA`

The map-state reset clears all `0x1F40` bytes of the flag grid at
`0x0049F1C0`, clears the three 16-bit fields at `0x00498050`, `0x00498054` and
`0x0049CEF0`, then resolves the `0x004AEB38` map container at byte extent
`0x9C50`. The returned pointer is the container data plus that extent, not the
container base. From that returned pointer it clears `20,000` words (`0x9C40`
bytes); the final 16 bytes inside the `0x9C50` container extent are preserved.

The routine then writes row advance `200`, pitch/width words `120` and `50`,
camera words `60` and `25`, and flag word `1`. It publishes the container extent
as four 16-bit words `0x4E28` into the backing allocation and computes
`0x4E28 + 25 * 200 + 60 = 0x61EC`, storing that same pointer in
`0x0049CEA4`, `0x0049CEA8` and `0x0049CEAC`. A native snapshot compares the full
flag block, the full `0x9C50`-byte returned map extent, every published word and
all four normalized pointers. The grid-table suite now has twelve matching
snapshots with output SHA-256
`a09fc529da892f07502865396c1958b0b84acf48e0b4a09ed8d7f269a5b17907`.

## `finish_status_world_transition`

Native address: `0x0042A054`

The transition clears the sentinel word at `0x0049EFA8`. In scene mode one it
reads both packed scene coordinates, resolves the `0x004AF490` container at
byte extent `0x2DC`, and unpacks all 128 `0x24`-byte source entries into the
fixed `0x40`-byte status records. A second pass clears each record marker and
rebuilds records whose marker contains `0x8000` and whose identifier high
nibble is `0x1000`, preserving the native field-read and create-call order.
It then switches to battle status, clears `0x004AAB94`, restores the map,
palette, action/notice text and status windows. Inactive mode executes only the
ordered mode-zero switch and map render.

Nine native vectors cover inactive mode, no matches, all matches, alternating
matches, first/middle/last matches, valid and invalid high nibbles, and all-zero
or all-`0xFF` seeds. They compare the complete ordered call trace, sentinel,
records, container, text buffers and final mode. Output SHA-256 is
`7eb9eeb829065a584ac2f3fcfdd25b75c77297162ffbc889f863e86f88602cb1`.

## `switch_status_mode`

Native address: `0x0042739B`

The status battle-layout switch first clears the fixed `0x70`-byte table at
`0x0049CEF8`, then walks the native map in layer, row and column order. In mode
one, every non-`0xFF` low tile byte creates and initializes a `0x3000` unit
record; reaching record `0x80` terminates immediately. High bytes `0x100` to
`0x800` map to the first eight 14-byte selector slots, which receive marker
`0x8000`, native map coordinates, transformed draw position and the fixed
`0x50` by `0x48` dimensions. The independent `0x900` branch only records the
last candidate and continues scanning. The table is scanned again at exit for
the first four marker bits as in the original routine.

Eleven native vectors cover no layer iteration, zero row/column bounds,
inactive and active cells, `0xFF` low bytes, early sentinel termination,
individual and mixed classifications, the `0xF900` path and invalid tile
values. They compare the ordered callback trace, all `0x70` selector bytes and
complete return state. Output SHA-256 is
`1da97a202c9ea0e37e638bb2424560f462c5c81d5f2301a0eda0e17c9331887f`.

## `retire_status_record`

Native address: `0x00429D44`

The status-record retirement path writes status `4` to record offset `0x30`,
reads the action slot from offset `0x3C`, clears the corresponding bit in the
global action mask at `0x00498070` when the low 16-bit slot is below 32, and
finally stores `0xFFFF` in the slot field. The upper half of the slot argument
is ignored by the native bit-clear helper.

Ten native vectors compare every byte of the `0x40` record and the complete
global mask. They cover slots zero, one, the middle, the last valid bit,
out-of-range `32` and `0xFFFF`, sparse and high-bit masks, and all-zero/all-one
seeds. Output SHA-256 is
`f12ba9c4a249c7c66e8dd6b766d63360684d5097dc7bf7cae5dd728306ef3b72`.

## `maintain_status_records`

Native address: `0x00429C95`

The maintenance loop resolves the first fixed status record once, then scans
128 records with a `0x40`-byte pointer stride. Records without marker bit
`0x8000` are skipped. A marked record whose `+0x30` state differs from two is
retired directly; a state-two record is first advanced through the native
status stream and is retired only when the low 16 bits of the stream result are
`0xFFFF`.

Eight native vectors compare all 8,192 bytes of the status-record table and the
final global action mask. Coverage includes no active records, all active
non-two records, alternating state/marker patterns, a continuing state-two
stream, an immediately finishing stream, first/last marker boundaries, sparse
markers, and several masks. Output SHA-256 is
`4feca82b5c089b131c85d0792258f5f04b72f763d1ed7e16fafa23cfd8a60495`.

## `check_status_occupancy`

Native address: `0x004295A6`

The occupancy check first probes the requested target at layer zero for a tile
whose high byte is `F0`, returning `0xFFFF` on a hit. When unit checking is
disabled it returns one. Otherwise it scans all 128 fixed status records,
skipping the record indices in globals `0x0049CEE4` and `0x00498078`, ignoring
records without marker bit `0x8000`, and rejecting the target when another
record lies in its inclusive three-by-three area. Candidate records outside the
native `8..90` coordinate window are ignored.

Thirteen native vectors cover a clear map, blocked map, disabled unit checking,
center and edge overlaps, adjacent coordinates, both skipped indices, and the
low/high validity boundaries. A derived map-probe callback verifies all six
arguments. Output SHA-256 is
`bb0f0794096abbcd37993c3aa5a91d5ef8bb6382fe428eafff5184e0967077ac`.

## `classify_status_pair_direction`

Native address: `0x00429AF7`

This spatial helper reads the x/y words of both fixed status records. Equal
coordinate pairs take the native path that reads object word `+0x2E` and
discards it. Unequal coordinates call the endpoint direction classifier with
the four low 16-bit coordinates and intentionally discard the classifier
result. The readable interface preserves both calls because their native
ordering and object access are observable in differential traces.

Eight vectors compare the exact path trace for equal coordinates, state changes
on the equal branch, independent x/y differences, simultaneous differences,
high-bit coordinates, wrapped word values and an adjacent boundary. Output
SHA-256 is
`5c53a8ab6cf2693d01c38c6702cceb114e1397770bad699def385f42eb4339c1`.

| `0x00419EED` | Drain one inclusive parent-window message range through `PeekMessageA(PM_REMOVE)` while the native import keeps returning nonzero | `drain_status_window_messages` | `differential-verified` |
| `0x00419EC4` | Drain message classes `0x200..0x209`, then `0x100..0x108`, preserving the native two-pass order | `drain_status_window_message_classes` | `differential-verified` |
| `0x00419F22` | Place the indexed 50-by-50 status window around the supplied anchor with the native per-index x offset and ignore selectors above three | `place_status_window` | `differential-verified` |
| `0x00419D22` | Initialize all four status-window handles and bits, create missing dialogs with their fixed procedures, drain messages, place/show/redraw every child, optionally wait, rebuild the action table and clear the low status byte | `initialize_status_windows` | `differential-verified` |
| `0x004196CC` | Initialize a seven-dword bitmap surface, load and rebuild the requested program-instance bitmap resource, detach its GDI handle, destroy the temporary surface in all paths and return the detached handle | `load_status_window_bitmap` | `differential-verified` |

| `0x00429FF6` | Load cursor resource `0x7F02`, save the previous cursor, clear globals `0x00498070`, `0x0049CEE4` and `0x0049CEE0` to `0`, `0xFFFF` and `0x00FF`, execute the five native reset stages and restore the cursor | `reset_runtime_world` | `differential-verified` |
| `0x0042A054` | Clear the status sentinel, unpack 128 fixed records, rebuild active high-nibble records, clear scene mode and restore battle/map windows, or run the inactive mode switch/render path | `finish_status_world_transition` | `differential-verified` |
| `0x0042739B` | Clear and rebuild the eight fixed selector entries while scanning map layers and cells, create mode-one unit records and assign `F100..F800` positions and dimensions | `switch_status_mode` | `differential-verified` |
| `0x00429D44` | Mark a status record retired, release its action-mask bit when valid, and clear the stored slot | `retire_status_record` | `differential-verified` |
| `0x00429C95` | Scan all 128 marked status records, advance state-two byte streams, and retire completed or non-two entries | `maintain_status_records` | `differential-verified` |
| `0x004295A6` | Probe map terrain and reject a three-by-three target area occupied by another marked status record | `check_status_occupancy` | `differential-verified` |
| `0x00429AF7` | Compare two record coordinates, preserving the native equal-coordinate state read or unequal-coordinate direction classification | `classify_status_pair_direction` | `differential-verified` |
| `0x0046EACC` | Paint the receiver and receiver `+0x24` through `0x0040E340` and `0x004663F9` with the same device context and window, preserving the second call result | `paint_list_control` | `differential-verified` |
| `0x0046CD5E` | Select the fixed `0x3C`-stride action row at `0x004AE4E0` by the low byte of the first argument, query `0x004443070` with the low byte of the second, and return the zero-extended low result byte | `list_control_table_byte` | `differential-verified` |
| `0x0046D1D5` | Return zero for a null global tracker, otherwise query `0x00462650` and return the output value only when the call reports success | `list_control_lookup` | `differential-verified` |
| `0x00461CB0` | Construct a `0x778`-byte primary dialog composite, open resource `0x148` against the global instance and game parent while discarding the result, then destroy the temporary composite in all paths | `show_primary_dialog_sequence` | `differential-verified` |
| `0x00461D18` | For full dword mode zero construct the `0x288`-byte lower dialog, open resource `0x147` and destroy it; for mode one construct the `0x784`-byte taller dialog, open resource `0x149` and destroy it; ignore every other mode without constructing an object | `show_mode_dialog_sequence` | `differential-verified` |
| `0x0046D96F` | Hide fixed window `0x004B601C`, reparent it to main window `0x004B6A68`, then destroy the receiver window chain through `0x0046E9DB` | `hide_reparent_list_control` | `differential-verified` |
| `0x0046D3F9` | Clear receiver `+0x28`, read the window at `+4`, activate its parent, and destroy the original window | `destroy_list_control_window` | `differential-verified` |
| `0x0046CBC9` | Decrement the image-list count while positive, destroy the fixed image list and clear the global at zero, then reset the action panel through `0x00464FEF` | `release_list_control_image_list` | `differential-verified` |
| `0x0046CC12` | Select the `0x3C`-stride action row by the first low byte, read through `0x00443070`, and unless that byte is `0xFF`, read the corresponding byte through `0x00443090` | `list_control_table_value` | `differential-verified` |
| `0x0046CD90` | Preserve incoming `EAX`/`ECX` high bytes around the two low-byte replacements, query virtual slot `+0x54`, format `%d` or `--`, and map the exact result to the native position constants | `format_list_control_value` | `differential-verified` |
| `0x0046CE1C` | Manage receiver `0x004B68D8`, binding at `WM_INITDIALOG` and forwarding through `0x0046AA02` with unconditional destroy dispatch | `list_control_window_run_slot_1` | `differential-verified` |
| `0x0046CEA9` | Manage receiver `0x004B68DC`, binding at `WM_INITDIALOG` and forwarding through `0x0046B7CE` with unconditional destroy dispatch | `list_control_window_run_slot_2` | `differential-verified` |
| `0x0046CF36` | Manage receiver `0x004B68E0`, binding at `WM_INITDIALOG` and forwarding through `0x0046C065` with unconditional destroy dispatch | `list_control_window_run_slot_3` | `differential-verified` |
| `0x0046D00B` | Manage receiver `0x004B68E4`, binding at `WM_INITDIALOG` and forwarding through `0x004680E7` with unconditional destroy dispatch | `list_control_window_run_slot_4` | `differential-verified` |
| `0x0046D0F8` | On `WM_INITDIALOG`, lazily allocate and initialize tracker `0x004B68E8`, register the dialog window and holder, store the window at holder `+4`, then require a successful lookup before forwarding the message through `0x0046D22E` and otherwise return zero | `dialog_tracking_window` | `differential-verified` |
| `0x0046D22E` | Dispatch the exact MFC message subset through vtable slots `0x00`, `0x08`, `0x0C`, `0x10`, `0x14`, `0x18`, `0x1C` and `0x20`, including the conditional bold update, both reparent paths and the `0x0047257E` repaint path while preserving the default-slot result | `dialog_tracking_message` | `differential-verified` |
| `0x0044049E` | Forward fixed arguments `0`, `0xFF` and `0xFF` to `0x004404BD` with the original receiver and discard the complete result | `reset_forwarded_object` | `differential-verified` |
| `0x0045BAB4` | Forward the low byte of the stack argument to `0x0045BA9E`, then read the window handle at receiver `+0` and call `EndDialog` with result zero | `close_forwarded_dialog` | `differential-verified` |
| `0x004350C0` | Replace only the low bytes of the pair address and second argument, forward those complete packed words with the original first and second arguments through `0x00442B03`, and preserve the native high register bytes | `dispatch_byte_pair` | `differential-verified` |
| `0x00425BE0` | Copy both stack dwords into a two-word local pair and forward the receiver, global window `0x004B6A68` and the pair through `0x00426241` | `dispatch_main_window_pair` | `differential-verified` |
| `0x004400A2` | Call the action-class reader and return one only when the low result byte is `2` or `4` | `action_class_is_two_or_four` | `differential-verified` |
| `0x0043FF6E` | Call the action-class reader and return one only for low result bytes `0`, `3`, `4`, `11`, `13`, `17` or `20` | `action_class_is_in_physical_set` | `differential-verified` |
| `0x004400E1` | Call the action-class reader and return one only for low result bytes `0`, `1`, `7`, `9`, `10`, `14`, `15` or `18` | `action_class_is_in_default_set` | `differential-verified` |
| `0x0044015A` | Do not forward the incoming stack argument; resolve record `0x004A1B68` plus the wrapping index times `0x48`, compare receiver `+0x10` with the unsigned score quotient by five, skip the mask call below that threshold, and otherwise return zero only when mask `0x20` is clear | `action_field_meets_fifth` | `differential-verified` |
| `0x004401A8` | Read the action-map byte at offset `0xC80` plus the row-major coordinate, bypass the class check only for `0xFF`, require class-record byte one for every other map byte, then return one exactly when the movement-cost low byte is not `0xFF` | `target_action_is_available` | `differential-verified` |
| `0x004402FC` | Copy the two-byte position from class record `+6`, scan native directions zero through three, skip neighbors whose x coordinate is `0xFF`, reject a target low byte of `0xFF` before scanning, and return one only when the first valid occupant result has a matching low byte | `target_in_neighbor_occupancy` | `differential-verified` |
| `0x00440252` | For receiver `+8` other than `0xFF`, preserve the receiver high address bytes while packing `+4` and `+8` as the two low bytes and return one exactly when the complete `0x004402FC` result is nonzero; for `0xFF`, compare `+9/+A` with `+6/+7`, then copy that pair and store state `3` only when the first `+0xE` read is `0` or the second read is `4` | `target_neighbor_decision` | `differential-verified` |
| `0x00406F54` | Select by the low argument byte and perform an unsigned clamp before writing: bytes `+0x15` through `+0x19` to at most `0xFF`, dword `+0x1C` to at most 500, byte `+0x20` to at most 250, and no write for selectors above six | `store_bounded_parameter` | `differential-verified` |
| `0x00449CAE` | Test the global mode predicate for any nonzero complete result, then store value `6` at fixed receiver `0x004B3D08` and refresh fixed receiver `0x004B4250` in that order, or perform no calls for zero | `refresh_editor_condition` | `differential-verified` |
| `0x00453EA8` | Poll fixed cursor tracker `0x00497FB0`, read dword `+0x18` and store it at receiver `+0x1B70`, then read dword `+0x1C` and store it at receiver `+0x1B74` in that order | `refresh_cursor_fields` | `differential-verified` |
| `0x0044F8A0` | Invoke fixed range repeat `0x00403380` at receiver `+0x19` with stride 5, count 250 and callback `0x0044F940`, then invoke `0x0045F710` at receiver `+0x508`, clear dword `+0x520` and `+0x14`, and return the original receiver | `initialize_object_storage` | `differential-verified` |
| `0x0044F153` | Encode the fixed receiver fields into 16 header bytes plus 250 five-byte entries, returning the first byte after the `0x4F2`-byte stream | `write_unit_state` | `differential-verified` |
| `0x0044F384` | Decode the 16-byte header and 250 five-byte entries into the receiver while preserving all untouched fields, then return the first unread stream byte | `read_unit_state` | `differential-verified` |
| `0x00442BF6` | Encode the fixed `0x26`-byte class record fields into a `0x1A`-byte little-endian stream, returning the first byte after it | `write_class_state` | `differential-verified` |
| `0x00442E26` | Decode the `0x1A`-byte class stream into the receiver fields with zero-extended dword stores and return the first unread stream byte | `read_class_state` | `differential-verified` |
| `0x0044F5BE` | Encode the unit record, `0x73` class records and `0x640`-byte map block into the `0x5000`-byte stream container, write the `0x1703`-byte payload at file offset zero and bracket the work with cursor modes `0x0E` and zero | `write_state_stream` | `differential-verified` |
| `0x0044F6E6` | Read `0x5000` bytes at file offset zero, decode the unit and `0x73` class records, copy the `0x640`-byte map block from the stream and bracket the work with cursor modes `0x0E` and zero | `read_state_stream` | `differential-verified` |
| `0x0044ED5B` | Refresh the selected surface and animated palette, store mode `4` at fixed receiver `0x004AC63C`, run the fixed save prompt in title mode 1, enter the save path only for nonzero prompt results, then always initialize text | `prompt_and_save_state` | `differential-verified` |
| `0x0044FAF1` | Read the low unit index and record coordinate at `+6`, preserve the otherwise unused string-length probe, return immediately for a zero value, subtract camera X/Y from the tile pixels, format native full-width digits, apply the signed viewport checks before adding text offset `0x38`, then configure state/color/tail/shadow, move and draw the `%u` value with the retained frame ordering | `draw_unit_coordinate_label` | `differential-verified` |
| `0x0044FC4B` | Convert the packed coordinate through camera tile origins, clamp the selected rectangle against the visible extent, walk the selected record through vertical boundaries and publish the final byte-packed coordinate | `clamp_map_selection` | `differential-verified` |
| `0x0044EBFD` | Refresh title content with selector zero, disable menu zero, clear the receiver overlay field, hide the action dialog and call `UpdateWindow` with the handle loaded from global `0x004B6A68`; when receiver byte `+1` equals two, wait on sequence object `0x00492F90` for result 2 or 4 while pumping a message after every call, scan low-byte unit indices 0 through `0x22`, require record state 2 and a clear action configuration, then re-read the action index for the saturating read and again before the store; finally reset the session and layout windows, prompt to save and process the sequence once more | `process_battle_phase` | `differential-verified` |
| `0x00425FE0` | Copy the handle loaded from `0x004B6A68` into receiver `+0`, clear `+8/+0C`, initialize the two 320-by-240 extent pairs at `+10/+14` and `+18/+1C`, convert `+10/+14` from client to screen coordinates through `ClientToScreen`, call `SetCursorPos` with the resulting X/Y, then install entry zero from cursor table `0x00497FF0` through `SetCursor` and return its complete result | `initialize_cursor_position` | `differential-verified` |
| `0x00425C60` | Load the fixed 24-entry cursor table at `0x00497FF0` in order: resources `0x7B, 0x7F, 0x79, 0x78, 0x7A, 0x75, 0x76, 0x74, 0x73, 0x77, 0x7D, 0x7E` use program instance `0x004B6A60`, while `0x7F00, 0x7F01, 0x7F02, 0x7F03, 0x7F04, 0x7F82, 0x7F83, 0x7F84, 0x7F85, 0x7F86, 0x7F88, 0x7F8A` use a null instance; stop at the first null handle and return zero, otherwise return one | `load_cursor_resources` | `differential-verified` |
| `0x0046EA8E` | Call `GetDlgItem` once with the window at receiver `+0x04` and identifier `0x521`, then invoke virtual slot `+0x24` on the nested object at receiver `+0x24` with `(window, 0x110, control, 0x521)` and discard its result | `initialize_nested_dialog_run_slot_1` | `differential-verified` |
| `0x0046EB6B` | Repeats the exact `0x0046EA8E` single lookup and nested initialization dispatch, including the fixed `0x521` lParam and discarded virtual result | `initialize_nested_dialog_run_slot_2` | `differential-verified` |
| `0x0046F2E7` | On message `0x111`, end the dialog at receiver `+0x04` with the low 16 bits of wparam, then always forward the complete message, wparam and lParam through virtual slot `+0x04` and return its complete result | `forward_dialog_message` | `differential-verified` |
| `0x0046B41F` | Resolve the selected dialog entry for every signed index, return zero for a negative index, otherwise test fixed unit-table entry `selected[0]` through `0x0040C7A9` with modifier `selected[2]` and return one unless the result is `0xFFFF` | `action_dialog_modified_entry_available` | `differential-verified` |
| `0x0046B742` | Resolve the selected dialog entry for every signed index, return zero for a negative index, otherwise test fixed unit-table entry `selected[0]` through `0x0040C7A9` with modifier zero and return one unless the result is `0xFFFF` | `action_dialog_entry_available` | `differential-verified` |
| `0x0046B6B6` | Byte-wrap the low command by subtracting `0x57`, write the command and wrapped index followed by two zero bytes and dword one into the stride-eight slot at receiver `+0x50`, then dispatch that slot pointer through verified action-window insertion `0x00473080` | `register_action_dialog_command` | `differential-verified` |
| `0x0046B3DA` | Resolve the selected dialog record through `0x00463F9C`, query receiver virtual slot `+0x20`, and only for a nonzero result play fixed sound zero through `0x00465392` then apply that exact record through `0x0046B043` | `dispatch_action_dialog_selection` | `differential-verified` |
| `0x0046B32A` | For mode byte `+0x14` zero initialize the six-entry action order `0/3/1/2/5/9` through `0x00463CFB` and reset the action menu through `0x004676EF`; otherwise send `0x1009` to window `+0x10`. Fill all records at `+0x54` through `0x0046677D` with filter `0xFF`, clear the current role through `0x00464D2B`, lay out the list through `0x004640CD`, then call `SetFocus` on window `+0x10` | `reset_action_dialog_records` | `differential-verified` |
| `0x0046B479` | Resolve the selected action condition value, open the quantity dialog inside the action capture scope with the first binding value, reread that binding after acceptance, write the full wrapped subtraction result, redraw when the old value exceeds the accepted quantity or remove/relayout when exhausted, add the wrapped condition-times-quantity cost to clamped state, display the resulting state value in control `0x475`, and destroy the temporary dialog object on every path | `apply_action_dialog_quantity` | `differential-verified` |
| `0x0046B043` | Preserve the native partial-`ECX` modifier composed of the receiver high bytes and selected byte two; advance fixed action state before selecting the two-label or three-label format path; on successful primary display enter the capture/update scope, delete the selected list value, relayout, unlock, add the condition value, update control `0x475`, and for selected slots below `0xC8` query the action icon, reacquire source and target identities in native order for the conversion label, display it in mode zero, register the mapped command only when adjustment returns one and clear the stride-eight slot; always post message `0x405` with the slot byte and release the capture scope | `apply_action_dialog_affordability` | `differential-verified` |
| `0x0046B5E0` | For mode byte `+0x14` zero initialize the five-entry action order `0/4/5/11/9` through `0x00463CFB` and reset the action menu through `0x004676EF`; otherwise send `0x1009` to window `+0x10`. Fill the command records at `+0x50` through `0x00466A73`, store zero at `+0x1C`, then lay out the list through `0x004640CD` | `reset_action_dialog_commands` | `differential-verified` |
| `0x00466A73` | Initialize all `0x11` eight-byte command records with letters `W` through `g`, query each binding from fixed table `0x004B0770`, notify window control `0x1004`, insert each bound record with the returned action low byte and return the inserted count | `fill_action_command_records` | `differential-verified` |
| `0x0046677D` | When requested fill all `200` eight-byte general action records from fixed table `0x004B0770` through its name, kind and extra slots, evaluate the optional predicate to a full dword, then scan for non-`0xFF` actions whose condition band matches the low filter byte unless that byte is `0xFF`, notify through `0x0041C3C0`, insert through `0x00463D83` and return the wrapped inserted count | `fill_action_dialog_records` | `differential-verified` |
| `0x00466B2D` | Read the current class low byte from fixed game record `0x004B0770`, select the `0x28`-byte row at `0x004AEB68 + class*0x28`, optionally fill `16` eight-byte records through slot `0x00472C30` with kind `1` and extra zero, evaluate the optional predicate, then apply the same `0xFF`, condition-band, notification, insertion and wrapped-count rules as the general path | `populate_current_class_action_records` | `differential-verified` |
| `0x0046B671` | Resolve the selected dialog record through `0x00463F9C`, query receiver virtual slot `+0x20`, and only for a nonzero result play fixed sound zero through `0x00465392` then apply that exact record through `0x0046B479` | `dispatch_action_dialog_quantity` | `differential-verified` |
| `0x0046BDAC` | Read system colours 15 and 8, override them to 13 and 14 when the control id matches `0x56F`, `0x572` or `0x575` selected by state byte `+0x28`, then draw mode one through `0x004715BA` and the selection detail through `0x0046A6AE` | `draw_action_dialog_selection` | `differential-verified` |
| `0x0046BE3B` | When the wrapped byte state at receiver `+0x28` changes, redraw the old and new controls below three using fixed ids `0x56F`, `0x572` and `0x575` with flags five, store the new byte and apply the exact record `FF 00 00 00 00 00 00 00` through `0x00468EBE` | `update_action_dialog_selection` | `differential-verified` |
| `0x0046B9DC` | If wrapped mode byte `+0x08` changes and owner window `+0x00` is visible, play forced direct sound zero through `0x004746AD`; mode zero hides the `+0x10` field of subobject `+0x6A0` and shows the `+0x10` field of subobject `+0x0C`, mode one reverses that order, and every path stores the new mode byte | `toggle_action_dialog_mode` | `differential-verified` |
| `0x0046B7CE` | On `WM_INITDIALOG`, initialize the receiver, dispatch `0x110` to subobjects `+0x0C` and `+0x6A0` with lparams `0x5B1` and `0x3EB` through vtable slot `+0x24`, link the secondary through `0x00472A30`, and select mode zero. For other messages dispatch the primary and then secondary, returning one if either handles the message; on a surviving device change with marker `0xFFFFFDD9`, send `0x130B` to the notification source and pass its low result byte to `0x0046B9DC`; on `WM_COMMAND` id two, call `EndDialog(dialog,0)` | `route_action_dialog_window_message` | `differential-verified` |
| `0x0046BC8D` | For a nonnegative index, resolve the selected record and controller source, validate the action through `0x00407907`, clear condition triplet `selected[1]` through `0x0040D4F3`, store the index at `+0x54`, copy the original eight-byte record and rewrite bytes zero/two/three to `FF/00/00`, play sound nine through `0x0047467A`, bracket the update, compare the signed `0x1028` and `0x1004` counts, commit through `0x00468D7E` and remove through `0x00463DFA` in the count-selected order, relayout, then pass virtual slot `+0x10`'s complete result to slot `+0x30` | `commit_action_dialog_selection` | `differential-verified` |
| `0x0046CC75` | Query virtual slot `+0x54` with the two byte arguments and map the signed result to fixed labels and ids: at least 12 `×`/`0x01000024`, 11 `★`/`0x01000026`, 10 `◎`/`0x0100005B`, 9 `○`/`0x0100003D`, 1 through 8 `△`/`0x01000075`, and zero or negative `--`/`0x0100001E`; format the selected fixed literal into the output buffer | `format_list_control_grade` | `differential-verified` |
| `0x0046E70C` | Query `IsWindowEnabled`; only for a zero result call `EnableWindow(window, 1)` and store dword one at receiver `+0x14`, then unconditionally attach the window through `0x0046280A` | `prepare_embedded_window` | `differential-verified` |
| `0x0046E9F9` | Require `IsWindow` to succeed and lookup of the window through `0x0046D1D5` to return an object, dispatch virtual slot `+0x24` with no stack arguments, and return one only when its complete result equals one | `probe_tracked_window` | `differential-verified` |
| `0x0046DB13` | For `WM_COMMAND` whose low wparam word equals one, dispatch virtual slot `+0x28` and discard its result, then always forward the complete message, wparam and lParam to `0x004758A0` and discard that result too | `handle_secondary_dialog_message` | `differential-verified` |
| `0x0046DD05` | Set the fixed deadline object `0x004B1B18` to two ticks, pump until it expires, play sound ten for receiver `+0x3C` zero or sound nine otherwise with restart flag one, then end the dialog at receiver `+0x04` with result one | `close_secondary_dialog` | `differential-verified` |
| `0x0046E81F` | If the receiver window owns capture on mouse movement, sign-extend the packed point, convert it to screen coordinates and move by the delta from globals `0x004B68F0/+0x4`; forward system command `0x205` as `WM_COMMAND` id two, begin dragging by capturing the window and saving the `0x7F86` cursor plus packed origin, and on captured button-up restore the saved cursor and release capture; always return zero | `handle_dialog_drag_message` | `differential-verified` |
| `0x0046D43A` | Select surface `0x14`, retain a frame, fill `(0x71,0x1B)` with width `0x00486928 - 0x94`, height `0x40`, mode zero and color `0x12`, set text color `0x1F`, render fragments at x `0x0E` from y `0x1F` through values below `0x5B` with pitch `0x14` using each native returned byte count, then release the frame and restore surface zero | `render_dialog_fragment` | `differential-verified` |
| `0x0046DCBB` | Clear the first `0x40` bytes of a `0x80`-byte local buffer, format the supplied native `wvsprintfA` format and complete variadic argument list into it, then forward the caller receiver plus `0x0C` and the resulting NUL-terminated bytes to `0x0046D43A` | `format_dialog_fragment` | `differential-verified` |
| `0x0046DDE0` | Select the unmasked `0x19`-byte entry at fixed table `0x004A1140` plus receiver `+0x44`; mode zero reads `receiver +0x3C` as zero, obtains the sell price through `0x0040C7A9` with modifier zero and formats `0x00486D88`, while nonzero mode obtains the buy price through `0x0040E070` and formats `0x00486D68`; multiply the low quantity byte at `+0x40` by that price with 32-bit wrap and forward quantity, entry identity and total in native argument order | `render_purchase_message` | `differential-verified` |
| `0x0046DD57` | Store the full action at `+0x44`, byte one at `+0x40`, the full flag at `+0x3C`, the low factor byte at `+0x41`, multiplier ten at `+0x48` and digit count one at `+0x4C`; while the unsigned multiplier is at most the factor byte, multiply it by ten with 32-bit wrap and increment the byte count, then tail-call `0x0046DC1C` with command `0x140`, the caller window, null text and the flag while preserving its return value | `initialize_quantity_dialog_default_calculate` | `differential-verified` |
| `0x0046DC1C` | Store the full flag at `+0x3C`, read the class half-byte from fixed state `004B0770`, read dword `+4` from table `004AEB68` plus the low class byte times `0x28`, create resource `0x159` under the supplied parent with that field through `0x0046D3D2`, render non-null text through `0x0046D43A`, capture the `0x0046D098` modal result, conditionally pump `0x0046D4D7` on subobject `+0x0C` when `+0x38` is nonzero and clear `+0x38`, always destroy that child through `0x0046D3F9`, and preserve the modal result | `initialize_quantity_dialog_default_initialize` | `differential-verified` |
| `0x0046E32E` | In zero mode set the fixed deadline to two ticks, wait, and play sound ten with restart one; then always end the dialog at receiver `+0x04` with the byte at `+0x40` and discard the `EndDialog` result | `confirm_quantity_dialog` | `differential-verified` |
| `0x0046E3C8` | Forward the child at receiver `+0x10` for `WM_SYSCOMMAND` `0x204` or `0x205`, return zero or the child result respectively, resolve `WM_ACTIVATE` through the `0x0046E7E6`/`0x00472C90` owner chain and activate the final owner unless already active, route secondary `WM_COMMAND` directly to command id two, send `0x00A5` and `0x0205` through the child before outer dispatch, and otherwise forward all message arguments through virtual slot `+0x04` | `handle_dialog_owner_message` | `differential-verified` |
| `0x0046DB60` | Read the fixed main-window and receiver-window rectangles, compute signed 32-bit center coordinates, read the nested child window through `0x0041A170`, raise the vertical coordinate to the child bottom when lower, then call `SetWindowPos` with zero size and flags five | `position_dialog_over_parent` | `differential-verified` |
| `0x0046F034` | Store the low class index byte at `+0x0C`, read the fixed `0x19`-byte entry band through `0x0040C6EA`, store the two selection bytes when the band is below two or `0xFF` pair otherwise, store count `200` at `+0x0D` and mode one at `+0x10`, then open dialog resource `0x149` with the fixed game window as parent | `initialize_unit_detail_dialog` | `differential-verified` |
| `0x0046EBC7` | Dispatch the receiver window and complete message through virtual slot `+0x24` on the embedded editors at `+0x18` and `+0x68`, short-circuit on the first nonzero result, handle notification `0xFFFFFDD9` by sending `0x130B` to the notified window and applying the low result byte through `0x0046EDBA`, then forward the untouched message through outer virtual slot `+0x04` | `handle_rich_edit_message` | `differential-verified` |
| `0x004680E7` | On `WM_INITDIALOG`, initialize the receiver through virtual slot `+0x28`, dispatch command `0x5B1` to embedded subobject `+0x5C` and command `0x3EB` to embedded subobject `+0xDB4`, then switch to rich-edit mode zero; for every other message dispatch the complete arguments to `+0x5C` before `+0xDB4` and return `1` on the first nonzero result; otherwise handle notification `0xFFFFFDD9` by sending `0x130B` to its target window and switching with the low result byte, or close command `2` through the parent window at `+0x50` | `handle_rich_edit_container_message` | `differential-verified` |
| `0x0046EDBA` | For low mode byte zero hide embedded window `+0x68` and show `+0x18`, for mode one hide `+0x18` and show `+0x68`, refresh the fixed sound control with sound zero only when the window being hidden was visible, and leave every other mode unchanged | `switch_rich_edit_mode` | `differential-verified` |
| `0x0046EC96` | Center the receiver window over fixed game window `0x004B6A68`, dispatch control `0x402` and `0x403` through editor slot `+0x24` with window, message `0x110`, control handle and control id, install control `0x405` into the tracker at `+0x0C`, format both fixed labels through `0x00486CC8` and `0x0048E784`, send `0x1307` with a sixteen-byte structure whose size is one and text pointer is at `+0x0C`, send `0x130C`, then select rich-edit mode zero | `initialize_dual_panel_dialog` | `differential-verified` |
| `0x0046EEE5` | Look up control `0x5CF`, dispatch it to the editor embedded at receiver `+0x0C` through virtual slot `+0x24` with message `0x110`, resize the embedded action panel to ten rows, convert control 2's screen origin to client coordinates, move it by the signed resize delta with flags `0xD`, extend the outer window by that delta with flags `0xE`, then center it over fixed game window `0x004B6A68` | `initialize_embedded_rich_edit_modal` | `differential-verified` |
| `0x0046F0AC` | Dispatch the message to the embedded editor at receiver `+0x14`; a nonzero virtual result returns one, otherwise item `0x2B` uses the default owner-draw path, result `0x405` conditionally inserts the low bytes at receiver `+0x0C/+0x0E/+0x0F` and ends the dialog, then the complete message forwards through the outer virtual slot `+0x04` | `handle_embedded_choice_dialog_message` | `differential-verified` |
| `0x0046F161` | Populate control `0x475` from fixed state `+0x0C`, attach control `0x56E` to the tracker at receiver `+0x6A8`, lay out controls `0x5B1/0x3EB`, send `0x130C`, disable and hide the list, show the replacement, initialize the editor at `+0x14`, insert receiver `+0x0C` as action zero, disable control 2, remove the system close command and center over the parent | `initialize_rich_edit_modal` | `differential-verified` |
| `0x0046F335` | Create the original negative-height 9-point Song font, measure each newline-delimited line with `GetTextExtentPoint32A` and a one-character `I` fallback for empty lines, resize control `0x534` and the dialog by the signed extent deltas, clear and replace the control style bit from receiver `+0x0C`, update the body and optional caption, traverse siblings from the last child to discover up to three case-insensitive `BUTTON` controls, stable-sort them by screen-left, distribute them over the remaining client width, focus every button with style bit zero set, and center the dialog over its parent | `layout_rich_edit_modal` | `differential-verified` |
| `0x0046FA85` | Refresh fixed control `0x523` and the selected `0x46`-byte record name at `0x522`, attach control `0x526` to receiver `+0x2028`, move that tracker to global image-list value `0x00492E10` and record byte `+0x10`, write the class name selected by record byte `+0x0F` through table `0x0048BD40`, write movement byte `+0x0E` at control `0x3F2`, format record index `+0x96` into control `0x525`, then invoke hit-area refresh, effect-area refresh, preview layout and surface-zero selection in order | `refresh_unit_info_preview` | `differential-verified` |
| `0x0046FC40` | Construct the temporary resource object, read record byte `+0x0C` with the `0xFF` to `0x10` fallback, open `HITAREA.E5`, decode into receiver `+0x24`, close the handle, hide fixed window `0x004B5FF8`, draw on surface `0x0B` with mode seven and zero configuration, restore surface zero and destroy the resource object | `refresh_hit_area_preview` | `differential-verified` |
| `0x0046FD6F` | Construct the temporary resource object, read record byte `+0x0D` with the `0xFF` to one fallback, open `EFFAREA.E5`, decode into receiver `+0x1024`, close the handle, hide fixed window `0x004B5FFC`, draw on surface `0x0C` with mode seven and zero configuration, restore surface zero and destroy the resource object | `refresh_effect_area_preview` | `differential-verified` |
| `0x0046FE96` | Resolve controls `0x527/0x528` in their parent client rectangles, center each over its fixed preview dimensions with signed 32-bit wrapping, size it by the unchanged dimensions plus two, independently reacquire and reparent each companion window, move it by the unchanged dimensions and finally show `0x004B5FF8` followed by `0x004B5FFC` with command five | `layout_unit_info_previews` | `differential-verified` |
| `0x00401E5C` | Sort records, rebuild collisions, release `WM_LBUTTONUP`, then for every byte layer retain a frame, present it, refresh an optional character overlay, capture each collision-or-move-all record before rendering every record, suppress timing after a nonzero cursor interaction result, restart sound when the layer record is available, release the frame and reset the deadline from receiver `+4`; the finally arm optionally waits and presents layer zero again | `run_scene_render_loop` | `differential-verified` |
| `0x00402016` | Exception-arm cleanup destroys all scene members and raises the native noncontinuable C++ exception with metadata `(0, 0)` | `scene_render_exception_cleanup` | `differential-verified` |
| `0x0040202D` | Finally-arm cleanup disables exception state and, when its stack flag is nonzero, waits once and presents layer zero with capture-only cleared | `finalize_scene_render_loop` | `differential-verified` |
| `0x004300C8` | Blend each indexed source pixel through the primary mask, optional secondary mask and palette factor into the destination, preserving the native early-copy paths, full-alpha reverse lookup, per-channel narrowing and palette reverse lookup | `blend_layered_bitmaps` | `differential-verified` |
| `0x00430369` | Compose the indexed layers into the supplied destination through `0x004300C8`, configure primary surface state and colors to zero, then draw the destination at the requested rectangle | `draw_layered_bitmap` | `differential-verified` |
| `0x00402CB5` | Center the requested camera rectangle, restore the prior capture only when the native coordinate comparison requires it, allocate the composite destination on first use, dispatch through the no-layer, shaded or two-layer path and restore the surface after the render frame | `render_scene_surface` | `differential-verified` |
| `0x00403014` | Wait for the scene worker, reset an inactive scene or render each byte-counted layer with retain, load, surface composition, timing, conditional sound restart, release and deadline update in native order, then wait once more and present the cached primary bitmap | `render_scene_composition` | `differential-verified` |
| `0x0040310A` | Exception-arm cleanup resets the scene with thread waiting enabled, raises the native metadata-(0, 0) C++ exception and returns continuation `0x00403123` exactly as the native handler does | `scene_composition_exception_cleanup` | `differential-verified` |
| `0x00403123` | Common unwind target resets the exception state and the scene with thread waiting enabled through the exact native frame and stack-cleanup convention | `finalize_scene_composition` | `differential-verified` |
| `0x0040B338` | Build the current-directory path from the resource-name argument, load that library, construct the icon list through `0x0040B19E` with fixed tail `100`, store and return the list in the receiver, free the library and preserve the native fifth-argument stack cleanup | `construct_icon_resource` | `differential-verified` |
| `0x0041581C` | Select packed value 9 and return 5 for low-word sentinel `0x8000`; otherwise publish `0xFF` and destroy the fixed CD-audio holder or select unsigned low-word-plus-two on that holder, returning 1 with dependency results ignored | `select_sequence_status` | `differential-verified` |
| `0x0045389F` | Initialize a two-byte coordinate pair to `0xFF/0xFF`, iterate directions zero through three through `0x004359F5`, copy both returned bytes, and call `0x00453840` only when the returned low x byte is not `0xFF` | `mark_adjacent_cells` | `differential-verified` |
| `0x00453913` | Iterate the signed `0x0048E250` offset table in native order as `(1,-1)`, `(1,1)`, `(-1,1)`, `(-1,-1)`, add each delta to the low byte coordinates with wrapping and pass the exact byte pair to `0x00453840` | `mark_diagonal_cells` | `differential-verified` |
| `0x00453978` | Read byte map height and width, iterate y in the outer byte loop and x in the inner byte loop, and call `0x00453840` for every row-major cell while zero dimensions suppress the loops | `mark_entire_map` | `differential-verified` |
| `0x00452898` | Mark the object byte coordinate first when the stack flag is nonzero, then dispatch object byte `+0x1B85` through the native 0..15 table: adjacent, adjacent plus diagonal, diagonal plus radius-two cardinals, diagonal plus radius-three bands and cardinals, diagonal plus the complete radius-four pattern, combined edge patterns, radius-four and radius-five diamonds, radius-two cardinals, the entire map, an empty default, and the two combined radius-three/radius-four variants while preserving every loop and helper-call order | `mark_map_outline` | `differential-verified` |
| `0x004539DC` | Store the selector low byte, copy the low X and Y bytes from the packed stack argument into `+0x1B86`/`+0x1B87`, clear exactly `0x640` zero bytes from the map-container cell buffer, and invoke `0x00452898` with the original include-center flag unless the selector is `0xFF` | `set_map_outline` | `differential-verified` |
| `0x00453A40` | Clear exactly `0x640` zero bytes from the map-container cell buffer, publish selector `0xFF` for unit byte `0xFF`, otherwise publish selector zero, resolve the unit entry at `0x004B2C50` plus index times `0x24`, copy its `+6`/`+7` coordinate bytes, bounds-check against the byte map dimensions, and set the selected row-major cell byte to one | `mark_unit_outline` | `differential-verified` |
| `0x004544D3` | Read signed origins `+4`/`+8`, subtract each truncating `0x30`-division quotient from the two byte coordinates with 32-bit wrapping, reject signed-negative and exclusive right/bottom coordinates, store `+0x54`/`+0x55`, select 1x1, 3x3 or 5x5 refresh extents from `+0x61`, apply zero-saturating byte subtraction of one or two through `0x0047FAD0` in x-then-y order, and refresh through `0x00453B48` | `resolve_map_cursor` | `differential-verified` |
| `0x00455298` | Initialize the two-byte coordinate scratch, require unit configuration byte `2`, drain the global render-frame lock through `0x0041E5F6`, copy the record `+6`/`+7` coordinate pair, prepare and center the map origin, resolve the occupied cursor cell, then reset the same unit record through `0x0044049E` in native order | `focus_map_on_unit` | `differential-verified` |
| `0x0045573C` | Read signed pixel origins `+0x48` and `+0x4C`, divide each by `0x30` toward zero with native 32-bit signed semantics, and animate the map to the low-byte results through `0x00454CEF` with Y requested before X | `recenter_map_origin` | `differential-verified` |
| `0x0045576D` | Convert signed camera origins to byte cell coordinates, exit on the `0xFF/0xFF` sentinel, render and capture the hover cell, resolve the cursor, choose the half-screen-adjusted 3x2 information panel, draw the fixed unit name and player or command type, compose four grayscale status icons and conditional overlays, release the frame, and optionally run the edge-scroll interaction while preserving every dependency call and final-state update in native order | `render_map_unit_hover` | `differential-verified` |
| `0x00454003` | Initialize the two-byte static cursor cell and exit registration, query the active game-window client rectangle, reject map and client boundaries plus inactive-window positions, convert signed pixel offsets with wrapping and native 32-bit division by `0x30`, apply the `+0x54` forced-invalid-x rule, compare both bytes, then only on change run prior-cell preparation, coordinate copy, frame retain, cursor resolve and frame release | `update_map_cursor_position` | `differential-verified` |
| `0x00455CB2` | Select cursor ten, publish map-active state one, start a four-tick delay, then poll the interaction code and deadline until interaction ends; each ready deadline toggles cursors ten/eleven, refreshes the cursor and map, increments fixed record byte `0x004B3D08+5` modulo eight and starts another four-tick delay before clearing map activity and selecting cursor zero | `scroll_map_cursor` | `differential-verified` |
| `0x0045533D` | Initialize both coordinate locals before the status-7/global-override gate, fill the 0x640-byte range map with `0xFF`, expand the mode- and identity-conditioned range, set and later clear the native outline, refresh the map, install the mode-specific action byte, run the selection loop with invalid-cell, empty-occupant and inverse identity-group retry prompts, then prepare the camera, refresh again, play the cancellation sound and wait only for a cancelled result before clearing object fields and cursor state | `select_unit_action` | `differential-verified` |
| `0x004560F0` | Read the identity dword at holder `+4`, resolve the first active unit record with that identity through `0x00456079`, require configuration byte `+0x0C` to equal 2 and the unsigned dword at `+0x10` to be nonzero, then return the identity or `0x0000FFFF` | `validate_unit_identity_in_second_field` | `differential-verified` |
| `0x004541A9` | Register the independent static coordinate pair once, initialize the cursor and occupied-cell state, enter the native interaction loop, honor the immediate mouse-button/edge exit, apply edge-delay map refresh and record increment ordering, refresh state only when the occupant changes, gate unit configuration and map-cell data, compare selected and hovered identity groups, render or reset the action panel, publish the visible action identity, and invalidate the first coordinate only after a normal loop exit | `select_map_interaction` | `differential-verified` |
| `0x00454709` | Update and copy the cursor coordinate, query the game client rectangle, select the auxiliary cursor for popup hits or the reserved top band, reject inactive windows, detect the left/right and top/bottom edge bands with their native viewport and map-limit gates, combine simultaneous directions into cursor values 3/5/7/9, publish global edge state, advance the camera by one or eight cells from the interaction code, clamp at all four map boundaries, then set a two-tick deadline, refresh map state, move the camera in mode zero and wait for timing | `update_map_interaction_state` | `differential-verified` |
| `0x00442613` | Store `0x0000FFFF` at object offset zero, the parameter low byte at `+4`, three `0xFF` bytes at `+6/+7/+8`, zero at `+E`, invoke verified byte setter `0x00443120` with zero, store zero at `+D`, then invoke verified word setter `0x00418CB0` with one while preserving native write and call order | `initialize_unit_record` | `differential-verified` |
| `0x004174A2` | Read selector two twice from the packed object stream, preserve the two separate reads and both `0x8000` sentinel paths, accept only values below `0x200`, return `5` for either sentinel, `1` for two distinct accepted values and zero for equal or out-of-range values | `classify_packed_identity` | `differential-verified` |
| `0x00432E21` | Reduce the index to its low byte, resolve the fixed `0x0048C950` table entry, read the stride-`0x0C` receiver entry coordinates at `+4/+8`, resolve four entries from fixed container `0x004AE4C8`, and draw the returned bitmap through `0x0047E09B` with the exact `0x40` by `0x50` extent | `draw_unit_frame` | `differential-verified` |
| `0x00432E7D` | Reduce the index to its low byte, resolve the fixed `0x0048C950` table entry, read the stride-`0x0C` receiver entry coordinates at `+4/+8`, resolve four entries from fixed container `0x004AE4C8`, and capture the returned bitmap through `0x0047E251` with the exact `0x40` by `0x50` extent | `capture_unit_frame` | `differential-verified` |
| `0x00432ED9` | Capture the indexed unit frame, decode its UI mask through `0x0041FC89`, and either blend the fifteen descending mask frames into the `0x20800` scratch entry or only restore the base frame, preserving every lookup, frame retain/release, draw, deadline and wait call | `animate_unit_frame` | `differential-verified` |
| `0x00432AF4` | Find the first matching identity among eight stride-`0x0C` entries, derive the native quarter-distance velocity and one-pixel fallback, clamp each signed coordinate step to the target, then run draw, position update, capture, frame restore, release, deadline and message-pump ordering until both coordinates arrive | `move_unit_frame` | `differential-verified` |
| `0x00433070` | Find the first matching identity among eight stride-`0x0C` entries, blend ascending mask frames zero through fifteen into the `0x20800` scratch entry at the stored coordinates, restore the base indexed frame, and clear the slot to `0xFFFF` with zero coordinates | `hide_unit_frame` | `differential-verified` |
| `0x004331BE` | Find the first `0xFFFF` slot, store the identity and x coordinate with y plus `0x28`, sample palette entry `0x3A` through `0x0047E9F1`, then prepare the indexed frame and animate appearance only when the sampled RGB is not exactly black | `show_unit_frame` | `differential-verified` |
| `0x004326AC` | Initialize the fixed twenty-five-entry order to records one through twenty-five, run twenty-five adjacent-swap passes comparing the unsigned record byte at `+0x27`, preserve equal ranks, and clear the fixed completion sentinel before and after sorting | `sort_action_record_order` | `differential-verified` |
| `0x004333D2` | Restore fixed transition text `0x0048C994` in mode `0x9D`, query fixed text `0x0048C9AC` in mode zero, and return one exactly when the query result low byte is zero | `query_campaign_transition` | `differential-verified` |
| `0x00433404` | Restore the transition header, invoke the six-argument selection routine with `0/0x9D/0xFF/0/1/1`, restore the mode-zero body, choose the two- or three-text `0x004B2C10` branch, query `0x0048CB50` and restore the matching footer before returning the normalized low-byte predicate | `prepare_campaign_transition` | `differential-verified` |
| `0x00433726` | Pass the packed-coordinate low word through `0x0044FA1F`, resolve fixed container `0x004AEB38`, write marker three at `0x1F40` plus the original coordinate x and y times map-width byte `0x004B422C`, then refresh the camera-relative one-cell region through `0x00453B48` | `mark_campaign_transition_tile` | `differential-verified` |
| `0x0043378D` | Pass the packed-coordinate low word through `0x0044FA1F`, resolve fixed container `0x004AEB38`, write marker `0xFF` at `0x1F40` plus the original coordinate x and y times map-width byte `0x004B422C`, then refresh the camera-relative one-cell region through `0x00453B48` | `clear_campaign_transition_tile` | `differential-verified` |
| `0x00432385` | Retain and draw the fixed full-screen bitmap at `(0,0x28)` with extent `0x280` by `0x190`, render the title rectangle, restore the palette and wait twenty ticks, then retain and render the production-group label through offsets three, two and one before release | `render_startup_title` | `differential-verified` |
| `0x00432546` | Retain and draw the fixed full-screen bitmap, render the edition label and wait twenty ticks, then render the first company label, release, render the second company label, release and wait eighty ticks | `render_startup_credits` | `differential-verified` |
| `0x00433359` | Initialize the transition, run the page sequence only after `0x00433404` succeeds, gate each subsequent page through `0x004333D2`, finish a successful sequence through `0x00433512`, run the two conditional global follow-ups and restore fixed closing text `0x0048C970` in mode `0x9D` | `render_campaign_transition_flow` | `differential-verified` |
| `0x0043353C` | Initialize the scratch pair, restore the explanation texts, advance and mark the packed map cell, run two interface selections, move and redraw the marker six rows with four-tick waits, reset the fixed action record, render three status events, refresh the map and clear the final marker | `render_campaign_transition_first_page` | `differential-verified` |
| `0x004337F4` | Initialize the scratch pair, restore the first explanation and mark the current cell, copy the action record coordinates and restore its fixed target, run the next selection and four-tick wait, move the marker one row, reset the action object, run four ordered status events and selections, render the action record and both map outlines with the exact score and variant calls, drive both direct-sound resets and finish the remaining event and text sequence | `render_campaign_transition_second_page` | `differential-verified` |
| `0x00433BC8` | Initialize the scratch pair, copy the action record coordinates for the first fixed-target restore, restore nineteen explanation texts, run five selections and seven status events, advance the marker one row then six rows with byte wraparound and four-tick waits, render the action record twice with the exact score, coordinates, outline and map-mode calls, initialize the fixed map state, drive four direct-sound resets, run the fixed dialog coordinate/state/finalization sequence and finish with the remaining marker, event and text sequence | `render_campaign_transition_third_page` | `differential-verified` |
| `0x0043419F` | Initialize the scratch pair, mark and move the transition cell through two Y decrements and one X increment with four-tick waits, invoke the hovered-unit panel at the exact byte coordinates, restore twenty-five texts with eleven selections and fourteen events, copy the action record coordinates into the fixed single-byte X-plus-one restore, move the marker through two X decrements and two Y increments back to the ending row, reset the action object and finish the action/map/direct-sound/text sequence | `render_campaign_transition_fourth_page` | `differential-verified` |
| `0x00434F84` | Resolve the record, action and primary unit pointers through three `0x00477ADC` identity lookups into the `0x004B2C50` stride-`0x24` records, copy the record coordinate to `0x004B2C18`, count resource probes zero through two, and scan all `0x68` stride-`0x19` records in order so a nonzero byte at `+0x18` with a zero probe at index plus three clears the follow-up flag | `initialize_campaign_transition` | `differential-verified` |
| `0x004347FF` | Select the one-resource, two-resource or three-plus-resource text/event sequence, query the branch-specific action choice, grow the fixed action record by the exact branch amount on success, apply the class-five 500 and class-six 250 score caps, and route every failure through its fixed texts, direct sound, delay and title arguments before restoring `0x0048DD40` | `run_campaign_transition_followup` | `differential-verified` |
| `0x00434D33` | Present the two selections and five status texts, query the unit-table choice, then scan all `0x68` stride-`0x19` records and insert every nonzero `+0x18` record as state-band two to `0xFF` or any other band to three, or run the fixed failure path with a 30000 delay before its title call | `run_campaign_transition_unit_table` | `differential-verified` |
| `0x00405C6C` | Draw through `0x00450984` with the receiver's first two bytes, zero arguments, `+0x428`, `+0x42C`, zero and one; read child byte `+0x2D` through `0x00406650`, update the child digit from that byte plus `+0x428`, then carry the secondary digit from `+0x42C` in mode zero | `refresh_action_value_display` | `differential-verified` |
| `0x00405889` | Walk the `0xFF`-terminated candidate bytes at receiver `+0x10`; for rows with nonzero attack or movement apply marker/state masks 8, `0x10`, 2 and 4, draw the row, apply class-five 500 and class-six 250 caps against candidate attack/movement, publish its score to the class action record in mode one, conditionally dispatch sound `0x57` through the record-byte-5 zero and fixed-binding branches, then clear mask `0x20` and retain the final candidate in byte one | `update_action_panel_secondary` | `differential-verified` |
| `0x00405E03` | Clear both `0x74`-byte candidate lanes, then score each `0xFF`-terminated candidate through the exact index-zero attack gate, condition-ratio random multiplier, signed three-halves truncation, `'9'` and `':'` zeroing, `'<'` movement transfer or attack-cap branches, and the repeated-read maximum updates for `+0x428`, `+0x42C` and `+0x430` | `update_action_panel_default_update` | `differential-verified` |
| `0x00406E17` | Add the signed amount to one of six record-backed statistic fields, or ignore the write for a field above six, using the native saturating helper limits `0xFF`, 500 and 250 and preserving byte/word return narrowing | `increment_action_value` | `differential-verified` |
| `0x004073B8` | Read the selected word, cap the requested progress against 50 minus byte `+0x2C`, scan seven tier/table lanes in order, apply repeated growth increments, update progress and set digit `0xFF` at the cap, then optionally emit the mode-gated progress event, sound and title calls and scan all `0x44` items for matching title events | `add_action_progress` | `differential-verified` |
| `0x004082D6` | For modes zero and one with a non-`0xFF` triple selector, derive the active lane limit three or six, add the requested value to the `+0x30 + mode*3` triple, carry each hundred through `+0x2F + mode*3` with one render per step, and store the remainder or `0xFF` at the limit | `set_action_secondary_digit` | `differential-verified` |
| `0x00408950` | Require selected word below `0x1A` and progress below `0x32`, add one progress step for every hundred in the requested value, store the remainder as byte `+0x2D` or `0xFF` when capped, and refresh the selected action | `set_action_digit` | `differential-verified` |
| `0x00408F2E` | Encode the action record's selected and score words, bytes `+2/+2A`, `+15..+19`, `+21..+25`, `+20`, `+2B..+2D`, three `+2E/+2F/+30` triples, `+27..+29` into exactly 32 bytes and return one past the final byte | `serialize_action_record` | `differential-verified` |
| `0x00409188` | Decode the same 32-byte field sequence into the action record, zero-extend selected and score words through dword writes, preserve all unmapped gaps and return one past the input | `deserialize_action_record` | `differential-verified` |
| `0x004089CB` | Read class byte `+2B` and signed-style decremented progress `+2C`; for classes through `0x26`, add the previous row in 15-point segments selected by class remainder, using a second previous-row accumulation for remainder two and 30-point progress, average tiers for indices through four, then add the current row with 32-bit wrapping | `calculate_action_growth` | `differential-verified` |
| `0x00407DEC` | Map selectors `0`, `1` and `2` to condition indices `-2`, `+0x24` and `+0x33` with 32-bit wrapping, require the matching condition band and predicate result, derive passive quarter tiers or active four-progress tiers and clamp explicit requests, store the indexed value and completion flags while forcing selector two's stored value to `0xFF`, then require the selected action record configuration and condition byte before publishing the wrapped condition index plus three | `select_action_growth` | `differential-verified` |
| `0x00407FE7` | Derive group `min(progress/12, 2)` and tier `progress < 0x24 ? (progress%12)/4+1 : 3`; when the decrement flag is nonzero subtract one from tier and, if it reaches zero, either force tier one/group zero or set tier three and subtract one from the group; scan class-row bytes `0..13` or `0xE..0x11`, index the matching 21- or 6-entry table by group plus half-slot times three, and write the selected byte, tier and zero/`0xFF` completion flag to lane offsets `0x2E` or `0x31` | `prepare_action_growth_row` | `differential-verified` |
| `0x0041A1B0` | Open `SVCMN.E5S` read-write; when `0x00418F5C` reports zero build the current-directory path, create the file, zero the full `0x6C`-byte block, replace the byte selected by the low eight argument bits and write the block at offset zero, otherwise write only the replacement byte at that selected offset, then close and release | `write_configuration_block` | `differential-verified` |
| `0x0041A284` | Open `SVCMN.E5S` read-write; when `0x00418F5C` reports zero build the current-directory path, create the file, zero and write the full `0x6C`-byte block, then read one byte at the offset selected by the low eight argument bits on either branch, close and release, and return the byte read | `read_configuration_block` | `differential-verified` |
| `0x0041B606` | Resolve fixed action record `0x004A1B68 + index*0x48`, source row `source_rows + index*0x20`, pass the low 16-bit index selector and caller variant to `0x00408BE3`, and discard the decoder return | `load_action_record` | `differential-verified` |
| `0x0041B6CF` | Load DATA.E5 stream one into fixed buffer `0x00496F60`; when loading succeeds parse exactly `0x68` consecutive source headers through `0x0040C537` into records starting at `0x004A1140` with stride `0x19`, and stop immediately on failure | `load_condition_records` | `differential-verified` |
| `0x0041B72F` | Load DATA.E5 stream three into fixed buffer `0x00496F60`; when loading succeeds copy exactly `0x35` consecutive source prefixes through `0x004093EF` into records starting at `0x004ABFA0` with stride `0x1B`, and stop immediately on failure | `load_class_records` | `differential-verified` |
| `0x0041B666` | Load DATA.E5 stream zero into fixed buffer `0x00496F60`; when loading succeeds decode exactly `0x200` records through `0x00408BE3` with low-16-bit selectors, variant zero and `0x20` source stride into fixed `0x48`-byte records at `0x004A1B68`, and stop immediately on failure | `load_unit_records` | `differential-verified` |
| `0x0041B78F` | Load DATA.E5 stream four into fixed buffer `0x00496F60`; when loading succeeds copy exactly `0x1B` `0x3C`-byte source blocks through `0x0040948A` into fixed records at `0x004AE4E0` with stride `0x3C`, and stop immediately on failure | `load_block_records` | `differential-verified` |
| `0x0041B7EF` | Load DATA.E5 stream two into fixed buffer `0x00496F60`; when loading succeeds decode exactly `0x3A` `0x24`-byte source headers through `0x0040DCCE` into fixed `0x28`-byte records at `0x004AEB68`, and stop immediately on failure | `load_header_records` | `differential-verified` |
| `0x0041B84F` | Load DATA.E5 stream five into fixed buffer `0x00496F60`; when loading succeeds decode exactly `0x44` `0x46`-byte source records through `0x0040DDAF` into fixed records at `0x004AF4C0` with stride `0x46`, and stop immediately on failure | `load_body_records` | `differential-verified` |
| `0x0041B639` | Execute the unconditional loader sequence stream zero, stream one, stream three, stream four, stream two, resource-state initialization for fixed receiver `0x00492E20`, and stream five in exact native order | `load_action_tables` | `differential-verified` |
| `0x0041B8EF` | Resolve a dialog item and query it through `0x0041B8AF`; set the caller-supplied mask at fixed receiver `0x004B0770` when the query returns one, otherwise clear that mask | `toggle_configuration_state_from_item` | `differential-verified` |
| `0x0041B92D` | Process the fixed five item/mask pairs, first checked choice and type button indices, flags `0x1000`/`0x2000` audio stop and close calls, selected sound-byte forwarding, mode item `0x5D0` message `0x147`, unequal resource-mode application, and visible-only invalidation/update of fixed secondary window `0x004B7508` in native order | `apply_configuration_window_selection` | `differential-verified` |
| `0x00449EA4` | Retain an outer render frame around the fixed `0x004B0758` notice buffer, invoke the centered full-screen renderer and release the outer frame; the original thiscall receiver has no behavioural effect | `render_fixed_centered_fullscreen_text` | `differential-verified` |
| `0x00449E52` | For receiver selector bytes below `0x3A`, load resource record `0xFA` plus the unsigned selector and move its first `0x16` bytes into fixed `0x004B0758`; the boundary and higher values make no resource or copy call | `set_notice_text_from_record` | `differential-verified` |
| `0x00449EF0` | Initialize and open the temporary `WEATHER.E5` resource, resolve palette block `0x1C7E0`, decode the receiver's six-column weather entry, close and destroy the resource in native order while ignoring close/destroy result branching | `load_weather_resource` | `differential-verified` |
| `0x0047622D` | Preserve the native signed half-width division by two and division by eight toward zero, unsigned half-length subtraction, surface `0x12` palette and full-surface rectangle, fixed `0x00492F38` text state and centered Y-one draw order, nested frame balance and final surface zero | `render_centered_fullscreen_text` | `differential-verified` |
| `0x004217FF` | Copy the fixed eleven-byte `MCALL00.E5` template, format the request low byte modulo 100 through `MCALL%02u.E5`, resolve palette entries from fixed container `0x004AE4C8`, load fixed event scene `0x00492788` with the pre-pushed `0x44C00` limit and preserve the loader's complete EAX result | `load_event_scene` | `differential-verified` |
| `0x004218A9` | Pass the third argument's effective low byte to `0x004217FF` and, only when its complete EAX result is nonzero, present the fixed event scene with the first two arguments as signed centre coordinates | `conditional_event_scene` | `differential-verified` |
| `0x0042097A` | For action low bytes zero through 19, select fixed record `0x004B2C50` with the unit index low byte and a `0x24` stride, read coordinates through `0x00403360`, resolve `0x00435991`, and test one of four five-entry native predicate groups; unknown actions return one without a record lookup | `action_condition_matches` | `differential-verified` |
| `0x00420E25` | Select the fixed unit record by the index low byte, set byte `0x1E` masks 8, 0x10, 2 or 4 for action codes `0x1F` through `0x25`, clear mask `0x1E` for codes `0x2E`, `0x2F` and `0x43`, then forward the record's dword offset-zero action index through `0x00479A01` on every path | `apply_action_properties` | `differential-verified` |
| `0x00420CB2` | Call target-range selector `0x00420BBD` with byte-truncated action and unit arguments, update direction-state byte 3/4/1/5 or the `0x0043FFED`-selected 2/0 index with enabled zero for actions `0x17` through `0x1E` and one for `0x30` through `0x38`, then forward the record's dword action index through `0x00479A01`; ignore selector result | `apply_action_direction` | `differential-verified` |
| `0x0042128B` | Read the action-class byte through `0x00425AB0`, gate on object dword `0x4A8`, require the action byte from `0x004065F0` to classify as condition two through `0x0040681A`, apply weight three for class two or class zero/one acting values not above the selected value, apply weight two only when class zero/one acting exceeds the selected record, and multiply the low byte from `0x004072BD` by the weight before unsigned division by ten | `action_condition_weight` | `differential-verified` |
| `0x004213A3` | Read acting and selected action bytes, require class zero through `0x00425AB0`, a nonzero slot dword selected by `slot & 0xFF`, and a nonzero `0x0043FF54` predicate; assign weight three only when selected exceeds acting and four otherwise, then recompute identity through `0x0045F670`, read the selected `0x48`-byte record through `0x004072BD`, and multiply its low byte before unsigned division by ten | `action_selection_weight` | `differential-verified` |
| `0x00480BD0` | Preserve the compiler adjustor-thunk sequence exactly: pop the return address, pop the first argument into ECX, exchange the remaining target pointer with the saved return address, and indirect-jump to the target so its return consumes both original arguments | `native_adjustor` | `differential-verified` |
| `0x00468BD1` | For a signed nonnegative index, call reset `0x00465392`, resolve the selected record through `0x00463F9C`, and apply that exact pointer through `0x004688EB`; a negative index performs no dependency calls | `refresh_selected_action_record` | `differential-verified` |
| `0x0046871C` | Resolve the controller through `0x00472F30` from receiver+`0x50`, evaluate `0x00407907` for each available eight-byte action slot, cache the condition value at slot+`0x04`, skip `0xFF` actions, then notify the action panel through `0x0046403F` | `refresh_action_record_condition_values` | `differential-verified` |
| `0x00468877` | Reject negative rows without dependencies; otherwise resolve the selected record, require the `0x00467146` selection predicate, measure the record's byte-indexed definition through `0x0040E070`, compare it with the shared value from `0x0040E1D0`, and return one exactly when the cost is not greater | `action_record_is_affordable` | `differential-verified` |
| `0x004683EF` | For a negative signed index pass the fixed `FF/00/00/01/00/00/00/00` record to `0x00468EBE` through the controller at receiver `+0x50`; otherwise resolve the selected record through `0x00463F9C` and pass that unchanged pointer to the same controller method | `display_selected_action_record_delta` | `differential-verified` |
| `0x0046878A` | For mode byte `+0x14` zero initialize the seven-entry action order `0/3/8/5/11/7/6` through `0x00463CFB` and reset the action menu through `0x004676EF`; otherwise send `0x1009` to window `+0x10`. Populate the action records at `+0x54` through `0x00466B2D` with filter `0xFF`, clear the current role through `0x00464D2B`, and lay out the list through `0x004640CD` without calling `SetFocus` | `initialize_action_dialog_record_order` | `differential-verified` |
| `0x00468448` | Query fixed action-request table `0x004B0770` through `0x0040D6E0`; below 200 entries insert source bytes `0/2/3` through `0x0040D79C` and return its byte result, otherwise mask the table half-byte through `0x0040D28F`, resolve unit record `0x004AEB68 + index*0x28` through `0x0045F670`, open fixed notice `0x0048E708` in mode zero on receiver `+0x0C` through `0x0046D9A4`, and return 200 | `locate_action_record_slot` | `differential-verified` |
| `0x004688EB` | Resolve the action cost from the `0x19`-byte definition row, keep the native byte-wrapped affordability factor unless the current value is strictly below its product, calculate a signed quantity inside the action capture scope, reject quantities below one, add the quantity to a second binding read, subtract the wrapped product from shared state, display the clamped result, measure each candidate twice for the old/new thresholds, notify candidates that became unaffordable, redraw and destroy the temporary object | `apply_action_record` | `differential-verified` |
| `0x00468C09` | Return zero immediately for a negative index; otherwise resolve the record through `0x00463F9C`, require a nonzero complete result from `0x00467146`, resolve the byte-indexed `0x19`-byte cost row, and accept only when its unsigned value does not exceed the shared state dword | `action_record_is_available` | `differential-verified` |
| `0x00468CDC` | Read the source and controller pointers from receiver offsets `0x20` and `0x24`; return success when the first indexed triple byte is `0xFF`; otherwise call the first getter again, place getters two and three at scan-block bytes two and three, call controller vtable slot `0x58`, reject scan bytes above 199, and reset the source triplet to `0xFF/0/0` | `remove_action_record` | `differential-verified` |
| `0x00468D7E` | Resolve the source at receiver+`0x20`; require nonzero `0x00407907` validation, resolve the record's byte band through `0x0040C6EA`, require `0x00468CDC` removal success, store `{record[0],record[2],record[3]}` at the band, notify `0x0046942A`, read the source word masked by `0x0FFF`, and forward it to `0x00479A01` | `commit_action_record` | `differential-verified` |
| `0x0046942A` | Resolve the controller through receiver `+0x20` and its action lookup `0x004065F0`; for action slots zero and one, a present lookup writes the current/empty text set, formats state through `0x004095E0`/`0x00409680`, initializes the `+0x30/+0x50` progress object with limit 100, invalidates and updates the control rectangle `0x58E/0x58F`, formats the unit label and shows the slot, while lookup `0xFF` writes four empty texts and hides it; then image object `+0x90+action*0x14` receives condition image `0x00472C70` or `0x68`, the `0x56F/0x572` control formats through fixed `0x00486CD0/0x00486CE0` with the condition identity or `0x00486CFC`, and `0x579/0x578` receives detail `0x00462005` or fixed no-condition text | `update_action_dialog_unit_details` | `differential-verified` |
| `0x00461E1B` | Return zero for action `0xFF`; otherwise compare the low-byte condition class, add either `+0x15` or the band-gated scaled unit value, and independently add the class-matched `+0x16` early-state value when its flag is set, preserving 32-bit accumulation | `action_record_stat_value` | `differential-verified` |
| `0x004693CD` | Write an empty string for a zero difference, `+%d` for positive values or `%d` for nonpositive values, then return the caller-provided buffer; the native this pointer is retained but unused | `format_action_delta` | `differential-verified` |
| `0x00468EBE` | Resolve the candidate action/unit from receiver index `+0x28` or the validated record band, evaluate the sixteen class-stat calls in native candidate-before-current order `5,5,6,6,0,0,2,2,1,1,3,3,4,4,7,7`, add eight differences to their corresponding panel stats, update nine numeric controls `0x471`, `0x495`, `0x496`, `0x49B`, `0x49D`, `0x49C`, `0x487`, `0x49E`, `0x49F`, format and write eight text controls, and return one | `display_action_record_delta` | `differential-verified` |
| `0x00403B8F` | Resolve the record at receiver `+0xC` and selector byte at receiver `+0`, read the unit attack icon and record mode, look up the base image at container `0x004AE4C8`, construct/open `UNIT_ATK.E5`, decode the icon into offset `0x6900`, close the resource, then for mode zero copy `0x4000` bytes into `0xA900`, mode one reverse `0x40` by `0x100` rows from `0xE900` into the base image, mode two copy into `0x6900`, and mode three copy into `0xE900`; every mode destroys the resource and higher modes perform no image operation | `preview_action_attack_image` | `differential-verified` |
| `0x00403D85` | Select `0x004B2C50 + receiver[1]*0x24`, read the special icon and mode, construct/open `UNIT_SPC.E5`, decode into offset `0x6900`, and close it; when indexed slots `+0x84` and `+0x254` are both zero, use normal images `0x7200`/`0x6900`/`0x7B00`, fixed offsets +/-8 and a `0x30` by `0x30` reversal for mode one, otherwise copy highlighted image `0x8400` and use displacement `4` or `8` selected by dword receiver `+0x604`; always destroy the resource | `preview_action_special_image` | `differential-verified` |
| `0x00404186` | Iterate byte entries from receiver `+0x11` through the `0xFF` terminator using the one-based list index, set receiver byte one, refresh the selected special image and two-byte coordinate pair, derive signed truncating camera cell coordinates and wrapped pixel origins, pass cell coordinates to the tile renderer but pixel coordinates to unit/image rendering, execute operation `0x11`'s zero-mode unit draw or image/label/sound sequence with four- and two-tick waits, execute operation `0x19`'s saturating value-minus-slot comparison against score/5 and set unit byte `+0xD` bit `0x20`, then restore receiver byte one from `+0x10` | `update_action_unit_preview` | `differential-verified` |
| `0x00406181` | Restore receiver byte one from the list head, return zero when global dword `0x00492E04` is nonzero or receiver byte `+0x608` is nonzero, otherwise call `0x00405CE6`, pass its low byte to `0x0047FB32` and retain one only when that predicate returns nonzero; always clear dword receiver `+0x604` before returning the 0/1 result | `check_action_ready` | `differential-verified` |
| `0x004061FC` | Store the acting and target bytes, bind `0x004B2C50 + acting*0x24` and `0x004A1B68 + class*0x48`, copy target coordinates into `+0x425`, derive the special class into `+0x424`, fill the `0x74`-byte arrays at `+0x10`, `+0x84`, `+0x254` and `+0x430` with `0xFF`/`0`/`0`/`0`, seed `+0x10` from the target, expand its candidate bytes at `+0x11`, clear `+0x428`, `+0x42C`, `+0x604`, `+0x60C` and `+0x610`, derive the `+0x600` predicate, and store the class into fixed state `0x004B5DF0` only when acting-unit byte `+4` is below `0x23` | `initialize_action_panel` | `differential-verified` |
| `0x004064F1` | Initialize with the acting and target bytes, clear byte `+0x608`, execute update/render/secondary/ready cycles until ready returns zero or the byte counter reaches two, test the complete ready result, then always refresh through `0x00405C6C` and run the tail panel update through `0x0040639A` | `run_action_panel` | `differential-verified` |
| `0x00405744` | Restore byte `+1` from `+0x10`; refresh the attack image, preserve the selected record state across the mode/`0xFF` selector updates and special preview, copy and follow the target record's packed coordinates through fixed map state `0x004B4250`, then when `+0x604` and the `0x19` random predicate are both nonzero format the unit text, refresh the target action map and restore through fixed state `0x004B5DF0` before the final panel close | `render_action_panel_default_render_slot_2` | `differential-verified` |
| `0x0040639A` | Restore byte `+1` from `+0x10`; reset and return when fixed dword `0x00492E04` exceeds one, validate marker `0x28` when it equals one, copy selected coordinates, publish receiver byte zero to `0x004B2C28`, reject zero field `+0x10`, mask 8, target marker `0x2C` and range results unequal to byte zero, then increment the fixed gate and re-enter `0x004064F1` with the selected unit and mode | `finish_action_panel` | `differential-verified` |
| `0x004351DA` | For equal unit indices return the selected record state through `0x0043E320`, or use the other record when either index is `0xFF`; otherwise read x then y through two separate `0x00403360` calls per unit, apply the native unsigned byte distances and the exact diagonal masks `7/3`, `4/1`, `6/3`, `5/1` for the eight relative classes, optionally write the paired base direction through `0x00406670`, and return the already-formed masked direction | `evaluate_unit_relative_direction` | `differential-verified` |
| `0x00435829` | Call `0x004351DA` with `(unit, mode, 0, 1, 0)` and refresh `0x004B2C50 + unit*0x24` through `0x0043FD34` with state one only for an exact result of one, otherwise state zero | `select_unit_action_image` | `differential-verified` |
| `0x0040C02F` | Scan all twenty-one dwords at `0x0048B230` without early exit and retain the last matching table index; when absent, read action-record byte `+0x26`, add three times that byte, a modulo-three random value and `0x15`, load record index plus `700` through `0x0040BF56`, translate every literal backslash-`n` pair to one newline while preserving other bytes, and terminate the caller buffer | `format_action_unit_message` | `differential-verified` |
| `0x00462174` | For unit index other than `0xFF`, resolve `0x004A1140 + unit*0x19` and call `0x0040C76E`; when its nested early-state predicate succeeds forward the unchanged signed index to `0x00461EF3`, otherwise write the zero-length string produced by the native `wsprintfA` call with the fixed empty format | `format_action_unit_label` | `differential-verified` |
| `0x0041DBBC` | Store the sound byte and definition pointer `0x004A1140 + sound*0x19`, read definition byte `+0x11` through `0x00409540`, store the unit byte and unit-record pointer `0x004B2C50 + unit*0x24`, resolve its class through `0x0045F670` into action-record pointer `0x004A1B68 + class*0x48`, then set state byte `+0x18` to one and dword `+0x1C` to zero | `initialize_action_sound_state` | `differential-verified` |
| `0x0041DC43` | Initialize byte zero and the bound record pointers, dispatch byte one through handlers for `0x3F`, `0x40`, `0x41`-`0x45`, `0x46`-`0x4A`, `0x4B` and `0x4C`, then if dword `+0x1C` is nonzero optionally decrement fixed configuration `0x004B0770` and refresh the action identity for record pointers `+8` then `+4`; return dword `+0x1C` unchanged | `dispatch_action_sound` | `differential-verified` |
| `0x0043DDA8` | Call `0x0041DC43` with fixed state `0x00497750`, the supplied sound, object byte `+4`, mode one and restart zero, then set bit 6 at object byte `+0x0D` only when the dispatch result is nonzero | `mark_action_sound_result` | `differential-verified` |
| `0x00450036` | Resolve the unit and action records, clamp the selected 4-by-3 region and derive camera-relative card coordinates; clamp all three deltas and `0xFF` channels; draw the complete name/action/class card and the three gauges; animate main values over five quarter-step frames and optional values over four third-step frames; wait for the final 4/8-tick delay and refresh the map | `draw_action_value_record` | `differential-verified` |
| `0x0045BC23` | Handle only `WM_COMMAND`, match its low `wParam` word, map command identifiers `0x507`/`0x508`/`0x509`/`0x50B` to display modes 1/2/3/4 on receiver `+0x24`, then forward the complete original message through virtual slot `+4` and preserve the full 32-bit result | `dispatch_settings_mode_command` | `differential-verified` |
| `0x0045BD05` | Read the control identifier through `GetDlgCtrlID`; draw dialog default control `2` with mode one and no custom parameters; otherwise map controls `0x507`/`0x508`/`0x509`/`0x50B` to image indices `0/1/2/3`, read fixed image-list context `0x00492E1C` into a two-dword parameter block and issue the shared mode-one owner draw | `draw_settings_mode_button` | `differential-verified` |
| `0x0045B9BB` | Read the dialog rectangle and desired origin at receiver `+8`/`+0C`; apply the native half-viewport horizontal rule with the `0x40` inset or framed width subtraction, center around the `0x30` vertical inset, clamp against the viewport bottom and zero, then convert through the parent client area and move without resizing or changing Z-order | `position_settings_window` | `differential-verified` |
| `0x0045BADB` | Store the supplied HWND in the embedded object at receiver `+0x24`, position that dialog, force receiver `+0x40` to one, then apply receiver `+0x34`/`+0x38`/`+0x3C`/`+0x40` to controls `0x507`/`0x508`/`0x509`/`0x50B` in exact `GetDlgItem` and `EnableWindow` order | `bind_settings_window_controls` | `differential-verified` |
| `0x0045B930` | For low-byte X `0xFF` write embedded origins `0x30/0x30`; otherwise compute wrapped origins from camera fields `+0x3C`/`+0x40` minus viewport fields `+4`/`+8` and low-byte coordinates multiplied by `0x30` | `position_embedded_settings_dialog` | `differential-verified` |
| `0x0045BBA0` | Clear the four mode-enable dwords at receiver `+0x34` through `+0x40` in native order, clear the embedded dialog handle, set embedded byte `+4` to `0xFF`, then derive the embedded origin from both supplied low coordinate bytes | `reset_settings_mode_controls` | `differential-verified` |
| `0x004044E9` | Run the fixed twenty-seven-frame action sequence, derive camera-relative attacker and target coordinates, capture both `0x40`-by-`0x40` regions, dispatch the attack, death/retreat, target-effect and label branches at frames `0/2/8/0xC/0xD/0xE/0xF/0x11/0x19`, expand the six deferred tinted death frames in exact retain/release/sound order, update the preview on frames `0x11/0x19`, and set each frame's one-tick deadline before pumping the message loop | `animate_action_unit_frames` | `differential-verified` |
| `0x0043E273` | Mask the unit index into the fixed `0x24`-byte record table and query status through `0x00425AD0`; when status is seven or global byte `0x004B4230` bit 2 is set, copy the coordinate word from `0x00403360` to a local and expand it through `0x00436586` with the requested mode, flags and blocked zero, accepting unless expansion returns `0xFF`; otherwise return global byte `0x004B2C28` | `validate_unit_range_destination` | `differential-verified` |
| `0x0040D2A9` | Saturate the requested byte delta against object byte `+0x12`, divide the effective delta by five, render five integer steps through `0x00476715`, set three-tick deadlines through `0x00403340`, alternate selector-zero action-window modes through `0x00476029`, pump `0x0042C4E0` after each step, then store the byte-wrapped final value and render one mode-zero frame with a one-tick deadline | `animate_loyalty_gauge` | `differential-verified` |
| `0x0040D3AE` | Saturate the decreasing byte delta at object byte `+0x12`, divide it by five, render five descending integer steps through `0x00476715`, set three-tick deadlines through `0x00403340`, alternate selector-one action-window modes through `0x00476029`, pump `0x0042C4E0` after each step, then store the byte-wrapped final value and render one selector-one mode-zero frame with a one-tick deadline | `animate_loyalty_gauge_decrease` | `differential-verified` |
| `0x0046B931` | Attach receiver windows `+0` and `+4` through `0x004623A6`, query fixed state `004B0770` through `0x0040E1D0` and write its value to dialog control `0x475`, attach a fresh handle for control `0x56E` to subobject `+0x778` through `0x0046280A`, then obtain fresh handles for controls `0x5B1` and `0x3EB` and pass a second fresh `0x56E` handle with fixed table `00486C78` through `0x00472281` | `initialize_action_dialog_values` | `differential-verified` |
| `0x0046BB6F` | Resolve the controller from receiver `+0x50` through field getter `0x00472F30`, visit all 200 eight-byte action records at `+0x58` in ascending order, replace each record dword `+4` through `0x00407907` only when its action byte is not `0xFF`, then refresh receiver window `+0x10` through `0x0046403F` | `refresh_action_dialog_records` | `differential-verified` |
| `0x0046BBE0` | For mode byte `+0x14` zero initialize the six-dword action order `0/3/1/2/5/8` through `0x00463CFB` and reset the action menu through `0x004676EF`; otherwise send `0x1009` to window `+0x10`. Then fill all 200 eight-byte records at `+0x58` through `0x0046677D` with filter `0xFF`, clear the current role through `0x00464D2B`, store `-1` at `+0x54`, and lay out the list through `0x004640CD` | `finish_action_dialog_setup` | `differential-verified` |
| `0x0046C4B9` | Return the alternate `0x1011` measurement from window `+0x10` for nonzero mode plus ten pixels; for mode zero query primary text `00486C48` twice when the first result plus five is at least 51, otherwise clamp to 51, then add 54 with signed comparison and 32-bit wrapping | `query_action_dialog_width` | `differential-verified` |
| `0x0046C43A` | Attach receiver parent and secondary windows `+0`/`+4`, bind dialog control `0x5B1` to primary subobject `+8`, invoke the function pointer at object `+0x28` with this field `+8`, prepare and finish secondary subobject `+0x6A0` with parent through `0x0044F960`/`0x00469C60`, then reattach the two receiver windows through `0x004623A6` | `finalize_action_dialog_list` | `differential-verified` |
| `0x0046BFA5` | Construct primary subobject `+8` through `0x004730B0` and secondary subobject `+0x6A0` through `0x004730D0`, clear receiver dword zero, cross-link primary `+0x50` to secondary through `0x00472A30` and secondary `+0x24` to primary through `0x00472FD0`, then return the receiver | `construct_action_dialog` | `differential-verified` |
| `0x0046BA91` | Locate an action index through `0x00468448`; below 200 write source bytes zero/two/three into record `+0x58+index*8`, store the index byte and dword one, initialize receiver dword `+0x54` through `0x0041C3C0` when it is `-1`, submit through `0x00463D83` with the current low byte, restore `+0x54` to `-1` and return the index byte | `insert_action_dialog_record` | `differential-verified` |
| `0x0046BEFB` | Consume only the low action byte and return immediately at three or above; require controller `+0x20` lookup through `0x004065F0` not to be `0xFF`, play fixed sound zero when `0x0040D6E0` reports at least 200 records, remove through `0x00468CDC`, then on success play sound one and notify `0x0046942A`, send overview `0x004698AF`, pass controller word `0x00409500 & 0xFFF` to `0x00479A01`, and relayout the secondary object at receiver `+0x24` through `0x004640CD` | `commit_action_dialog_action` | `differential-verified` |
| `0x004698DD` | Load the dialog from receiver `+4` and apply the complete enabled flag to the fixed 50-control table; when disabled, hide fixed window `004B600C` and disable controls `0x403/0x404`; when enabled, show that window with command five, refresh both rectangles through `0x00469A5E`, query list `0x44A` through messages `0x147/0x146`, enable `0x403` when the first signed count is positive and `0x404` when the first count is less than the second count minus one | `set_action_dialog_enabled` | `differential-verified` |
| `0x00469A5E` | Load the dialog from receiver `+4`; for controls `0x58E` and `0x58F` in order, obtain the child, query its client rectangle into the same reused stack rectangle through `0x00461B6A`, invalidate that rectangle on the dialog with erase false, then update the dialog; all native return values are ignored | `refresh_action_dialog_control_rectangles` | `differential-verified` |
| `0x00469C60` | Attach controls `0x582/0x583/0x584` to the stride-`0x14` holders at `+0x90`, query fixed action state `0x00492E14` after each attach and install it through `0x0046337D`; reparent the fixed overlay `0x004B600C` to control `0x434`, read that control's parent-client rectangle, center and resize it through `SetWindowPos` flags `0xC`, move and show the overlay, insert each of the `0xAE` records whose `0x0041A190` predicate is clear, clear the list, notify selection code nine, then query `GetDeviceCaps(0x5A)`, compute `MulDiv(9,caps,0x48)+2` with wrapping and send list spacing `0x153` before releasing the DC | `finish_action_dialog` | `differential-verified` |
| `0x00469ADC` | Resolve list `0x44A` from receiver `+4`, read visible count through `0x147`, add the signed delta with 32-bit wrapping, read total count through `0x146`, clamp a negative candidate to zero or a candidate at/above total to `total-1`, and only when it differs from the first count send `0x14E` with the candidate and notify `0x00469ECB` using code nine and a null window | `scroll_action_dialog_selection` | `differential-verified` |
| `0x00469B7E` | Read the screen cursor, resolve its top-level window by repeatedly testing `GetWindowLongA(-16)` for `0x40000000` and walking `GetParent`, require control `0x590` to be enabled and that top-level window to equal receiver `+4`, then test controls `0x590`, `0x591` and `0x592` in order through `GetWindowRect` and `PtInRect`, returning their zero-based index or three when none contains the cursor | `hit_test_action_dialog_controls` | `differential-verified` |
| `0x00469ECB` | Resolve list `0x44A` when the explicit window is null; code seven plays fixed sound zero, code ten plays sound one only when that resolved window has focus, and code nine handles an empty list through `0x004698DD`, updates controls `0x403/0x404`, reads item state through `0x148`, and on a changed selection conditionally plays sound zero, stores receiver `+0x20`, sends overview `0x004698AF`, decodes the record through `0x0047FA40/0x004075A7/0x0041FC89`, draws it through the native surface path, refreshes detail slots zero through two and invokes virtual slot `+0x54` on receiver `+0x24` | `notify_action_dialog_selection` | `differential-verified` |
| `0x0046A77F` | Walk receiver `+4` to its top-level window by the native extended-style test, reject immediately when receiver `+0x2C` is nonzero, otherwise call `0x0046E7E6` for the terminal window and return one only when it finds no owner | `can_begin_action_dialog_mouse` | `differential-verified` |
| `0x0046A6AE` | Scan the fixed detail controls `0x58E` and `0x58F` in order, compare each resolved child with the supplied window, call `IsWindowEnabled` only for the matching child, and render every enabled match through receiver `+0x30 + index*0x20` with the child client rectangle, null text and mode five; mismatches and disabled matches continue to the next control | `draw_action_dialog_detail` | `differential-verified` |
| `0x0046A1A3` | Initialize the normal and selected tile resources once and register the exact cleanup callback; query global mode before dialog item `0x44A`, transform the cursor against the list rectangle and draw-item rectangle, select hover and disabled colors, require the item window to match, destructively expand a positive-left draw rectangle, clip and draw the selected tiled resource with solid-fill fallback, obtain the record, draw the two labels and separator, apply the condition/class threshold unless hovered, then draw the class text and delete the region on every matching path | `paint_action_dialog_item_default_paint` | `differential-verified` |
| `0x0046A7E8` | Mask the final argument to 16 bits but compare it with the full 32-bit `-1`, preserving the machine code's always-taken path; require `0x0046A77F`, call `0x00469B7E`, dispatch virtual slot `+4` with the byte result, and on results below three capture receiver `+4` and return one | `begin_action_dialog_mouse` | `differential-verified` |
| `0x0046A852` | Require `GetCapture` to equal receiver `+4`, call `0x00469B7E`, dispatch virtual slot `+4` with the byte result, release capture when the result is three or above, ignore both stack arguments and return zero | `update_action_dialog_mouse` | `differential-verified` |
| `0x0046A917` | Construct subobjects receiver `+0xC`, `+0xE0`, `+0x1B0` and `+0x27C` in that order through `0x00473010`, `0x00473060`, `0x00472F50` and `0x0040E290`; clear dword zero and byte `+8`; cross-link receiver `+0xC+0x50` to `+0x1B0` through `0x00472A30` and `+0x1B0+0x24` back to `+0xC` through `0x00472FD0`; return the receiver | `construct_action_dialog_container` | `differential-verified` |
| `0x0046A89E` | Consume only the low selection byte and return at three or above; resolve receiver `+0x20` as the controller, reject lookup `0x004065F0` only when its low byte is `0xFF`, read `0x00409680` before `0x004095E0`, repeat the lookup instead of reusing its first result, and open receiver `+4` through `0x0040BEF7` as window, repeated lookup, `0x2F` state and `0x30` state | `commit_action_dialog_action_selection` | `differential-verified` |
| `0x0046AA02` | On `WM_INITDIALOG`, initialize the receiver, send command `0x3EB` to subobject `+0xE0`, command `0x5B1` to subobject `+0x0C`, prepare and finish action object `+0x1B0`, then close mode zero; for all other messages dispatch `+0x0C` before `+0xE0` and handle mouse-down, destroy, owner notification, paint, sizing, commands `0x403/2/0x404/0x44A`, color, mouse movement and capture-close with the exact native argument widths and return values | `action_dialog_window_procedure` | `differential-verified` |
| `0x0046C065` | On `WM_INITDIALOG`, dispatch message `0x110` with lParam `0x5B1` through primary subobject `+8`, then finalize list subobject `+0x6A0`; for every non-color message return `1` when the primary dispatch succeeds; otherwise handle mouse-down beginning, destroy reset and parent clearing, paint, sizing, commands `0x403/2/0x404/0x44A`, color dispatch, mouse movement and left/right release only while capture still matches, using virtual selection slots `2/3` and balanced receiver increment/decrement | `handle_action_dialog_list_message` | `differential-verified` |
| `0x0046AF6E` | Compare the wrapped mode byte `+0x08` with the requested byte and, when different and owner window `+0x00` is visible, play forced direct sound zero; mode zero enables object `+0x1B0`, hides the `+0xE0` child window and shows the `+0x0C` window, mode one disables the object and reverses those two window operations, other modes perform neither branch, and every path stores the wrapped mode byte | `set_action_dialog_visibility_mode` | `differential-verified` |
| `0x0046AEB8` | Center owner window `+0x00` over anchor `+0x04`, publish the `+0x0C` field of fixed state `0x004B0770` to control `0x475`, retrieve control `0x56D`, attach it to subobject `+0x27C`, retrieve controls `0x5B1` then `0x3EB`, configure the `0x56D` column header with fixed table `0x00486C60`, and send `0x130C` with zero payload to the attached control | `initialize_action_dialog_default_initialize` | `differential-verified` |
| `0x0046A118` | Return zero without touching output unless the selector is exactly `0x44A`; otherwise read the list client width into output `+0x0C`, obtain the owner DC, query device index `0x5A`, store `MulDiv(9,caps,0x48)+2` with 32-bit wraparound at output `+0x10`, release the DC and return one | `size_action_dialog_list` | `differential-verified` |
| `0x00469E77` | Load the runtime overlay and game-window globals, hide the overlay, select surface `0x10` and refresh it, configure primary-surface state zero with colors `0x1F` and zero, reselect surface zero, then set the overlay parent to the game window in that exact order | `reset_action_dialog_overlay` | `differential-verified` |
| `0x0046D4D7` | Install the 300 ms metric timer and cursor-table index `10`; pump while receiver `+0x28` and `GetMessageA` remain nonzero; toggle the cursor for a same-window undragged `WM_SYSCOMMAND`; update drag and cursor state for mouse movement and button-down and then jump directly back to the loop as the native dispatch table does; handle `WM_SETCURSOR` close markers and current-pointer reset with the same direct jump; clear the session for close, focus loss and button-up; translate then dispatch only other surviving messages; finally restore the previous cursor and kill the timer while preserving the `KillTimer` result in EAX | `pump_list_control_messages` | `differential-verified` |
| `0x0046D749` | Store receiver `+8` as zero, then read the current `0x00486928` width and `0x0048692C` height rather than fixed constants; use them for the background inset, right strip, fill extent, fixed list-window resize and final placement while decoding and drawing the selected record, reparenting and showing fixed window `0x004B601C`, translating client point `(0x10,0x38)` to screen coordinates and returning the final `SetWindowPos` result | `initialize_list_control` | `differential-verified` |
| `0x0046E1AC` | Perform native unsigned division by receiver `+0x48`; take the cleared path when translation failed or the signed remainder is non-positive, otherwise repeatedly subtract one tenth of the multiplier until the result is below factor byte `+0x41`; store quantity byte `+0x40`, update fixed control `0x59D` and its character/width message, render the purchase message and enable control one. The cleared path writes empty text, clears the quantity, disables control one and formats the mode-selected price through the fixed action table after the exact condition/scaled and identity calls | `update_quantity_dialog_value` | `differential-verified` |
| `0x0046DE9C` | On `WM_NOTIFY`, hide the caret of the first handle when notification field `+8` equals `0x100`; on command `0x300` for control `0x59D`, and unconditionally for `WM_VSCROLL`, read signed-translated integer `0x59D` and forward it to `0x0046E1AC`; then dispatch the original message through virtual slot `+4`, preserving its EAX result and the native `ret 0xC` boundary | `handle_quantity_dialog_message` | `differential-verified` |
| `0x0046DFA0` | Send `CB_RESETCONTENT` and `CB_SETCURSEL` to combo `0x59E` from factor byte `+0x41`, focus and select edit `0x59D`, update its value through `0x0046E1AC`, format control `0x59C` with the mode-selected fixed price and set button one text; nonzero mode queries the low action byte through fixed record `0x004B0770`, and binding `0x63` or above formats the fixed note, disables edits `0x59D`/`0x59C`, clears quantity byte `+0x40` and dispatches virtual slot `+0x10`. Preserve the binding byte or virtual method result in EAX | `initialize_quantity_dialog_controls` | `differential-verified` |
| `0x0041BADD` | Dispatch configuration-dialog initialization, commands, owner-draw, color and IME messages with the native return values; initialize controls for `WM_INITDIALOG`, apply the selection and end with one for command one, end with one for command two, invalidate and update the parent for mode-combo notification nine, temporarily apply and restore the selected resource mode around list drawing and the three `WM_CTLCOLOR*` drawing paths, and reparent or repaint for the native IME messages | `configuration_window_procedure` | `differential-verified` |
| `0x0041BDB1` | Synchronize the five configuration-state mask controls, three choice controls and three type controls, clear combo `0x5D0`, requery the fixed item count on every loop condition, append each descriptor with `0x0143`, read the selected resource mode and select it with `0x014E` | `initialize_configuration_window_controls` | `differential-verified` |
| `0x0041C069` | Handle `WM_INITDIALOG`, owner draw, the static/edit/button color paths, IME reparenting and repaint, then match command identifiers against the low 16 bits of `wParam`; commands `0x403`, `0x404`, `0x422` and `0x423` end the dialog before storing selections zero through three, with only `0x423` returning one, while all draw and IME paths return one and every other message returns zero | `selection_window_procedure` | `differential-verified` |
| `0x00468834` | Reject negative signed action-record indices without invoking dependencies; for nonnegative indices resolve the record through `0x00463F9C`, validate it through `0x004684CC`, and only on a nonzero validation result load receiver `+0x50` and submit that exact controller and record through `0x00468D7E` | `submit_action_record` | `differential-verified` |
| `0x004684CC` | Require a nonzero record dword at `+4`, play sound zero, measure the action and retain the initial current-value query, derive the `0x004065F0` lookup index through the `0x0040C6EA` state band, reject the full 200-entry table through a zero-mode fixed notice, otherwise format and confirm through `0x0046D9A4`; on acceptance subtract the measured cost, update control `0x475`, re-query the item count before each row, select rows crossing from affordable to unaffordable, redraw the submitted record and release capture depth | `validate_action_record` | `differential-verified` |
| `0x0045A6BF` | Resolve one configured unit by identity, reject a missing record before touching state, mask both coordinates to their low bytes and reject coordinates at or beyond the byte map dimensions, clear mask `0x80`, apply the position through `0x0044268C`, and return one | `configure_action_unit_position` | `differential-verified` |
| `0x0045A751` | Resolve both configured units by identity, reject either failed lookup, clear mask `0x80` on the first, read byte `+4` from the second through `0x0041C2B0`, store that byte at `+8` on the first through `0x00443140`, and return one | `copy_action_unit_configuration` | `differential-verified` |
| `0x0045A7B7` | Resolve one configured unit by identity, set mask `0x80`, run `0x00441744` with both unchanged stack arguments, clear mask `0x80` after the reset sequence, and return one; a missing identity returns `-1` without touching state | `reset_action_unit_state` | `differential-verified` |
| `0x0045A80F` | Initialize a native coordinate pair, clamp both inclusive end coordinates to `0x004B422C/0x004B422D` minus one, scan rows and then columns, reject empty or nonconfigured tiles, read state byte `+5` through `0x0043FC1A`, match selector `0..3` exactly or selectors `4/5/6` by state groups, and call `0x0045A7B7` with `0x0045F670(record)` plus both unchanged parameters for every matching tile | `reset_action_units_in_region` | `differential-verified` |
| `0x00459D8B` | Resolve one configured unit and low selector byte; reject a missing unit, selector seven or above, or a nonzero `0x0041A190` result; clear mask `0x80`, store the byte at `0x0048E380 + selector*4` through `0x00442669`, copy another configuration for selectors `3/5`, configure the supplied byte coordinates for selectors `4/6`, and return one | `commit_action_unit_selection` | `differential-verified` |
| `0x00459E79` | Initialize a native coordinate pair, clamp both inclusive end coordinates to the byte map bounds, scan rows and then columns, reject empty or nonconfigured tiles, read the state byte through `0x0043FC1A`, match selectors `0..3` exactly or selectors `4/5/6` by state groups, and call `0x00459D8B` for every match with `0x0045F670(record)`, the commit selector, configuration identity and unchanged byte coordinate arguments | `commit_action_units_in_region` | `differential-verified` |
| `0x0045A46E` | Resolve the unit identity and its `0x004A1B68 + identity*0x48` roster group, preserve equal, missing and configuration-three paths, reuse the source record only for identity-group one with destination group zero, otherwise scan free records in `0..0x22` or `0x23..0x72`, reset and store the roster group when no slot exists, copy and reinitialize a different slot, derive mode `0/1` or availability-derived `2/3`, and perform the ordered image, map, group-zero status and fixed-map initialization sequence | `assign_action_unit_group` | `differential-verified` |
| `0x004664CB` | Construct an `0x98`-byte layout composite, store the supplied text pointer at its nested `+0x24` target, open resource `0x11A` with the current game parent, destroy the temporary object, and return only the low byte of the dialog result | `show_layout_text_dialog` | `differential-verified` |
| `0x0043DD2B` | Construct an `0x10C`-byte text composite, store the supplied text pointer at its nested `+0x24` target, open resource `0xF2` with the current game parent, destroy the temporary object, and preserve the full result | `show_composite_text_dialog` | `differential-verified` |
| `0x0043DCDC` | Return when object mask bit two is set; otherwise repeatedly open resource `0xF2`, stop when the low result byte is `0xFF`, and pass every other low byte to the verified action-sound marker with the unchanged object | `dispatch_text_dialog_results` | `differential-verified` |
| `0x004573C1` | Read the unsigned identity through `0x0045F670` and action class through `0x0041DF70`, return one for identities `0xA2..0xA9` or classes `0x31/0x32`, and otherwise return zero; both readers run in native order even when the identity interval matches | `requires_animated_unit_move` | `differential-verified` |
| `0x00429733` | Gate on zero word `0x0049EFA8` and complete state `0x004ABF9C != 2`, truncate the mode and value to 16 bits, invoke `0x004182A4` for mode zero or `0x004181DD` for mode one against fixed scene `0x00492F90`, ignore every other mode, and always return zero | `dispatch_scene_transition_update` | `differential-verified` |
| `0x00443AED` | Configure selected primary surface `4` with color `0x12`, optionally draw the fixed `0x270`-by-`0x80` resource-`0x24000` backdrop, reject an absent bitmap or kind `0xFF`, derive zero or `0x10` inset from extent `0x60`, overlay at bitmap X and receiver Y minus the inset, select resource `0x1C000` for kind `1` or `0x20000` otherwise, and draw the square extent | `draw_dialog_bitmap` | `differential-verified` |
| `0x00443C1D` | Clamp the unsigned horizontal destination first to receiver `+0x78` and then to `receiver +0x7C - width - 1` when the wrapped sum reaches the maximum, publish width in the separate bitmap header `+0x24`, select resource `0x1C000` for header kind `1` or `0x20000` otherwise, copy exactly `0x4000` pixel bytes into it, configure surface `4`/color `0x12`, and draw the unchanged pixel, Y, width and height arguments | `blit_clamped_dialog_bitmap` | `differential-verified` |
| `0x0046823A` | Center the dialog from receiver `+0x50` over the anchor at `+0x54`, install child `0x405` as the `+0xE8C` tracked window, resolve children `0x5B1` and `0x3EB`, lay out the fixed `0x486CA0` two-column header, and send message `0x130C` with zero arguments | `initialize_action_dialog_header` | `differential-verified` |
| `0x00459777` | Scan all `0x73` `0x24`-byte unit records for the first 32-bit identity; unless its configuration byte `0x0C` is two, rescan for the second identity without clearing a prior match, then require state two and center fixed map `0x004B4250` on the selected packed coordinate low/high bytes; records carrying mask bits two and four clear bit six, refresh, drain, display their own identity and restore bit six before a second refresh, while the other path drains and displays the own identity; when no valid record remains, drain and display the requested second identity | `display_action_status_text` | `differential-verified` |
| `0x00457428` | Find the first state-two unit among all `0x73` 24-byte records by action identity; apply a sentinel facing directly or require a second active record and derive the relative direction from both unit bytes; optionally center the fixed map and wait eight ticks before playing sound six; reselect the action image, re-read facing for the four-value rotation switch, preserve bit six around the map refresh when mask bits two and four are both present, and perform the optional final eight-tick wait | `update_action_unit_facing` | `differential-verified` |
| `0x00442B03` | For a zero final flag, read configuration state one or state zero/two/three with the native second state read for every non-one value; state one stores state two, refreshes the requested image, queries the action class and nearest compatible tile, while state two clears the old occupancy marker and refreshes; both then write the visible X/Y bytes, write the unit occupancy marker and refresh the action map; a nonzero final flag returns one without changing the record or invoking helpers | `apply_unit_map_position` | `differential-verified` |
| `0x0041C762` | Decode `UNIT_SPC.E5` through the action icon and `ITEM.E5` through object byte zero, stage the `0x900` workspace and `0x400` mask, reacquire coordinates for the origin and relative-tile calls, draw and blink the first record's unit sprite and `0x20`-by-`0x20` item overlay with five/ten-tick waits and sound `0x29`, then capture and palette-blend sixteen `0x20`-by-`0x20` frames over the second record; for a non-`0xFF` effect load `MEFF.E5` with limit `0x44C00`, append the object's `+3` byte once, conditionally present with finalize flag one, destroy the temporary scene, store one at object `+0x1C` and reset the temporary resource record | `show_action_unit_image_effect` | `differential-verified` |
| `0x0042BA29` | Initialize two owned-handle records, open `MARK.E5` in read mode, resolve the fixed marker container at `0x004AEB50`, seek to zero and request `0x1C7E0` bytes without branching on open, probe, read or close results, then perform the direct file-record close, file-record wrapper close and runtime-record wrapper close in native order | `load_mark_resource` | `differential-verified` |
| `0x0041CCDF` | For nonzero mode select a unit with the unit, interaction, range-four and class bytes; stop on `0xFF` and otherwise store the selected unit record at `+8` and its action-class record at `+0x10`. Mode zero copies bytes `2` to `3`, dword `+4` to `+8` and dword `+0xC` to `+0x10`. The common path checks availability with the sound, selected unit and suppress zero; reads the display delta from the selected unit record with the sound byte; shows effect `-1`; copies the unit coordinate pair to `+0x19`; follows the map; draws the action card with the selected unit, copied mode, negated delta and delayed one; then caps the selected unit's current attack plus the delta | `resolve_action_unit_attack` | `differential-verified` |
