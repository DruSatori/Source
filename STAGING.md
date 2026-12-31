# Staging branch for app_server fixes

**This is a test branch, not a release.** It is current RenkuOS/Source main plus all finished app_server fixes that are waiting for review, so that they can be used and tested together. Nothing is reviewed here: that happens in the pull requests to RenkuOS/Source, a few at a time.

- Every fix has its own branch and pull request. This branch only merges them, one merge commit each.
- Don't base pull requests on this branch, and don't fix anything here directly. The only commit of its own is "staging: adjust fixes that meet here", for places where two fixes touch each other.
- A new fix is merged here once its own test passes. When main moves on, main is merged here too, everything is built for x86_64 and arm64, and all tests run again.
- app_server, libbe.so and libgame.so belong together. Take all three from the same build.
- A fix that main has taken goes off the list below.

Based on main 3f9a96ad18 (2026-12-31).

Tested with app_server, libbe.so and libgame.so from this branch: all 106 tests of the fixes, a run with real programs, and `server_restart_test` twice (it restarts app_server while programs draw) pass on an N100 (x86_64). The same passes in an arm64 virtual machine, except for two tests that can't run there: `direct_window_cursor_test` can't see the cursor in its frame buffer, and `glyph_counts_test` refuses to run with that much free memory. Tracker and Deskbar, using this libbe.so, still answered after the restarts. On a Raspberry Pi 4 (arm64), 102 tests, the real programs and `server_restart_test` twice pass. The other four skipped themselves: `direct_window_cursor_test` can't get the frame buffer there, the screen has no mode for `window_screen_inactive_test` and `window_screen_mode_test`, and its workspaces had different modes for `workspaces_view_test`.

## In review now

- [#2428](https://github.com/RenkuOS/Source/pull/2428) app: give back reserved address space with the area
- [#2429](https://github.com/RenkuOS/Source/pull/2429) app_server: count each mask in the clip mask cache once
- [#2430](https://github.com/RenkuOS/Source/pull/2430) app_server: fix deadlocks between window and app list lock
- [#2449](https://github.com/RenkuOS/Source/pull/2449) libbe: don't hang when app_server is restarted
- [#2451](https://github.com/RenkuOS/Source/pull/2451) app_server: don't crash when a window can't be created
- [#2465](https://github.com/RenkuOS/Source/pull/2465) app_server: fix clipping in scrolled views
- [#2467](https://github.com/RenkuOS/Source/pull/2467) app_server: keep clip pictures within their mask bitmap
- [#2492](https://github.com/RenkuOS/Source/pull/2492) app_server: keep the clip masks that are in use in the cache
- [#2502](https://github.com/RenkuOS/Source/pull/2502) app_server: don't hang on invalid or huge numbers
- [#2503](https://github.com/RenkuOS/Source/pull/2503) kernel, drivers: don't draw the console to a deleted frame buffer

## Waiting (drafts)

- [#2431](https://github.com/RenkuOS/Source/pull/2431) app_server: fix endless loop when a font file is renamed
- [#2432](https://github.com/RenkuOS/Source/pull/2432) app: let link messages be larger than 64 KiB
- [#2433](https://github.com/RenkuOS/Source/pull/2433) app_server: fix leaked pictures and lost nested ones
- [#2445](https://github.com/RenkuOS/Source/pull/2445) app_server: answer GetMouse() without locking all windows
- [#2446](https://github.com/RenkuOS/Source/pull/2446) app_server: check the size and the locations of text
- [#2447](https://github.com/RenkuOS/Source/pull/2447) app_server: end layers in hidden views
- [#2448](https://github.com/RenkuOS/Source/pull/2448) app_server: check sizes before allocating for drawing
- [#2452](https://github.com/RenkuOS/Source/pull/2452) app_server: take the screen back from dead applications
- [#2453](https://github.com/RenkuOS/Source/pull/2453) app_server: draw at the right place in layers
- [#2454](https://github.com/RenkuOS/Source/pull/2454) app_server: send delayed messages in time
- [#2455](https://github.com/RenkuOS/Source/pull/2455) app_server: send lost update requests again
- [#2456](https://github.com/RenkuOS/Source/pull/2456) app_server: keep input events for busy windows
- [#2457](https://github.com/RenkuOS/Source/pull/2457) app_server: keep recently used fonts in the glyph cache
- [#2459](https://github.com/RenkuOS/Source/pull/2459) app_server: check cursors and drag bitmaps
- [#2460](https://github.com/RenkuOS/Source/pull/2460) app_server: handle views with many pushed states
- [#2461](https://github.com/RenkuOS/Source/pull/2461) app_server: keep scaled bitmap parts free of their neighbors
- [#2462](https://github.com/RenkuOS/Source/pull/2462) app_server: refuse malformed requests
- [#2463](https://github.com/RenkuOS/Source/pull/2463) app_server: don't block font requests for new fonts
- [#2464](https://github.com/RenkuOS/Source/pull/2464) interface: ask app_server less often
- [#2468](https://github.com/RenkuOS/Source/pull/2468) libbe: keep the low UI color when a view is attached
- [#2469](https://github.com/RenkuOS/Source/pull/2469) app_server: don't draw gradients with colors from the stack
- [#2470](https://github.com/RenkuOS/Source/pull/2470) app_server: always set the functions of a drawing mode
- [#2471](https://github.com/RenkuOS/Source/pull/2471) app_server: draw rotated text at the given locations
- [#2472](https://github.com/RenkuOS/Source/pull/2472) app_server: kern the right pairs of glyphs
- [#2473](https://github.com/RenkuOS/Source/pull/2473) app_server: put gradients of lines and picture shapes in place
- [#2474](https://github.com/RenkuOS/Source/pull/2474) app_server: copy the rects of a region in the order they have
- [#2475](https://github.com/RenkuOS/Source/pull/2475) app_server: record string locations and clipping regions right
- [#2476](https://github.com/RenkuOS/Source/pull/2476) libbe: don't wait for the pen location and transform
- [#2477](https://github.com/RenkuOS/Source/pull/2477) app_server: use cached glyphs for text under a clip mask
- [#2478](https://github.com/RenkuOS/Source/pull/2478) app_server: keep the drawing state of a view over a layer
- [#2480](https://github.com/RenkuOS/Source/pull/2480) BDirectWindow: release the buffer of a closed window
- [#2481](https://github.com/RenkuOS/Source/pull/2481) libbe: don't wait for app_server to set a view's cursor
- [#2482](https://github.com/RenkuOS/Source/pull/2482) app_server: don't redraw while all windows are locked
- [#2483](https://github.com/RenkuOS/Source/pull/2483) app_server: scale round rects, gradients and spacing with the view
- [#2484](https://github.com/RenkuOS/Source/pull/2484) app_server: determine the bounds of layers and clip pictures correctly
- [#2487](https://github.com/RenkuOS/Source/pull/2487) app_server: restore the drawing state after playing a picture
- [#2488](https://github.com/RenkuOS/Source/pull/2488) Interface Kit: record the right pattern and font size in pictures
- [#2489](https://github.com/RenkuOS/Source/pull/2489) app_server: don't composite direct windows that can't be seen
- [#2490](https://github.com/RenkuOS/Source/pull/2490) app_server: clip color glyphs to the alpha mask
- [#2491](https://github.com/RenkuOS/Source/pull/2491) app_server: don't composite while the display is off
- [#2493](https://github.com/RenkuOS/Source/pull/2493) app_server: clip to shapes with arcs correctly
- [#2495](https://github.com/RenkuOS/Source/pull/2495) app_server: tell screen observers about flipped frames
- [#2496](https://github.com/RenkuOS/Source/pull/2496) app_server: clip where the same shape would be drawn
- [#2497](https://github.com/RenkuOS/Source/pull/2497) app_server: check the layers in picture data
- [#2498](https://github.com/RenkuOS/Source/pull/2498) app_server: find loaded fonts in pictures and layers
- [#2499](https://github.com/RenkuOS/Source/pull/2499) app_server: limit the number of nested clip masks
- [#2500](https://github.com/RenkuOS/Source/pull/2500) app_server: draw layers with the state they began with
- [#2501](https://github.com/RenkuOS/Source/pull/2501) app_server: forget windows that close during a drag
- [#2504](https://github.com/RenkuOS/Source/pull/2504) app_server: let programs load fonts with the same name
- [#2505](https://github.com/RenkuOS/Source/pull/2505) app_server: follow the fill rule when clipping to a shape
- [#2506](https://github.com/RenkuOS/Source/pull/2506) app_server: draw tiled view bitmaps up to the last pixel
- [#2507](https://github.com/RenkuOS/Source/pull/2507) app_server: use soft clips for bitmaps in B_OP_COPY
- [#2509](https://github.com/RenkuOS/Source/pull/2509) app_server: send the right deltas to a remote desktop
- [#2510](https://github.com/RenkuOS/Source/pull/2510) app_server: let a new client take over a remote desktop
- [#2511](https://github.com/RenkuOS/Source/pull/2511) app_server: keep remote screen sizes from the local mouse
- [#2512](https://github.com/RenkuOS/Source/pull/2512) app_server: send new remote clients the drawing state
- [#2514](https://github.com/RenkuOS/Source/pull/2514) app_server: tell remote clients when the clipping shrinks
- [#2519](https://github.com/RenkuOS/Source/pull/2519) RemoteDesktop: draw gradients and send double clicks
- [#2533](https://github.com/RenkuOS/Source/pull/2533) libbe: reconnect bitmaps before windows draw again (on top of 2449)
- [#2534](https://github.com/RenkuOS/Source/pull/2534) libbe: don't cache text widths app_server did not send (on top of 2449)
- [#2537](https://github.com/RenkuOS/Source/pull/2537) libbe: reconnect bitmaps that accept views (on top of 2449 and 2533)
- [#2539](https://github.com/RenkuOS/Source/pull/2539) app_server: don't composite what covered windows draw
- [#2545](https://github.com/RenkuOS/Source/pull/2545) libbe: reconnect off-screen bitmaps whose lock is held (on top of 2537)
- [#2546](https://github.com/RenkuOS/Source/pull/2546) libbe: restore custom cursors after app_server was restarted (on top of 2449 and 2533)
- [#2547](https://github.com/RenkuOS/Source/pull/2547) libbe: free shared memory after app_server was restarted (on top of 2449 and 2533)
- [#2552](https://github.com/RenkuOS/Source/pull/2552) app_server: scale composited bitmaps faster (on top of 2461)
- [#2564](https://github.com/RenkuOS/Source/pull/2564) app_server: scale bitmaps fast in moved and scaled views (on top of 2552)
- [#2565](https://github.com/RenkuOS/Source/pull/2565) app_server: fill gradients faster (on top of 2469)
- [#2596](https://github.com/RenkuOS/Source/pull/2596) app_server: honor the focal point of radial gradients
- [#2597](https://github.com/RenkuOS/Source/pull/2597) HaikuDepot: don't lay out text with unset widths
- [#2598](https://github.com/RenkuOS/Source/pull/2598) libgame: stop direct windows that lose app_server
- [#2599](https://github.com/RenkuOS/Source/pull/2599) libbe: map the shared colors read-only
- [#2600](https://github.com/RenkuOS/Source/pull/2600) app_server: check the tab counts of groups to restore
- [#2601](https://github.com/RenkuOS/Source/pull/2601) app_server: scale the font of a view state from the client (on top of 2464)
- [#2602](https://github.com/RenkuOS/Source/pull/2602) libbe: keep all pictures over a restart of app_server (on top of 2449)
- [#2603](https://github.com/RenkuOS/Source/pull/2603) libbe: update fonts and scale after reconnecting to app_server (on top of 2449)
- [#2604](https://github.com/RenkuOS/Source/pull/2604) app_server: answer Stack & Tile requests only when expected (on top of 2600)
- [#2605](https://github.com/RenkuOS/Source/pull/2605) app_server: don't send uninitialized memory in glyph replies
- [#2626](https://github.com/RenkuOS/Source/pull/2626) libbe: keep workspaces and limits after app_server was restarted (on top of 2449)
- [#2627](https://github.com/RenkuOS/Source/pull/2627) libbe: keep the clipping region after app_server was restarted (on top of 2449)
- [#2628](https://github.com/RenkuOS/Source/pull/2628) libbe: keep the cursor hidden after app_server was restarted (on top of 2546)
- [#2629](https://github.com/RenkuOS/Source/pull/2629) app_server: restore the feel of windows leaving full screen
- [#2630](https://github.com/RenkuOS/Source/pull/2630) libgame: don't crash if an inactive BWindowScreen is used
- [#2631](https://github.com/RenkuOS/Source/pull/2631) libgame: reconnect direct windows after app_server was restarted (on top of 2598 and 2449)
- [#2632](https://github.com/RenkuOS/Source/pull/2632) app_server: free the paths of fonts programs load
- [#2636](https://github.com/RenkuOS/Source/pull/2636) libgame: don't wait for the app_server link to map direct windows (on top of 2598; takes the place of the `DirectWindow.cpp` part of 2480)
- [#2637](https://github.com/RenkuOS/Source/pull/2637) libbe: return the errors of window stack requests
- [#2638](https://github.com/RenkuOS/Source/pull/2638) app_server: free glyph shapes when out of memory
- [#2639](https://github.com/RenkuOS/Source/pull/2639) app_server: refuse font instances that don't exist
- [#2640](https://github.com/RenkuOS/Source/pull/2640) app_server: limit how many characters programs ask about
- [#2641](https://github.com/RenkuOS/Source/pull/2641) libgame: keep the mode of a BWindowScreen that is left (on top of 2630)
- [#2642](https://github.com/RenkuOS/Source/pull/2642) libbe: keep window subsets after app_server was restarted (on top of 2626 and 2449)
- [#2643](https://github.com/RenkuOS/Source/pull/2643) app_server: don't hang when input_server does
- [#2644](https://github.com/RenkuOS/Source/pull/2644) app_server: don't use closed windows in window subsets
- [#2645](https://github.com/RenkuOS/Source/pull/2645) app_server: hide the cursor only while a full screen window is seen (on top of 2629)
- [#2646](https://github.com/RenkuOS/Source/pull/2646) app_server: keep workspace views updated if shown on another workspace
- [#2647](https://github.com/RenkuOS/Source/pull/2647) app_server: don't show windows of other workspaces when minimized
- [#2649](https://github.com/RenkuOS/Source/pull/2649) app_server: cache large glyphs, too
- [#2650](https://github.com/RenkuOS/Source/pull/2650) libbe: reconnect windows that wait for a dialog (on top of 2642)
- [#2651](https://github.com/RenkuOS/Source/pull/2651) libbe: fix a deadlock when draggers are switched on or off
- [#2652](https://github.com/RenkuOS/Source/pull/2652) libbe: reconnect applications that wait for an alert (on top of 2449)
- [#2653](https://github.com/RenkuOS/Source/pull/2653) app_server: ignore late replies of remote clients
- [#2655](https://github.com/RenkuOS/Source/pull/2655) app_server: keep tiled windows on their workspace
- [#2656](https://github.com/RenkuOS/Source/pull/2656) app_server: don't wait for a remote client that isn't there (on top of 2510 and 2512)
