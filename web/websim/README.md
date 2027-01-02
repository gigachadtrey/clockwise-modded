Extra files for the Websim page (https://websim.com/@Trey6383/clockwise-modded-web), next to its `index.html`.
Add before the `clockwise/clockwise.js` script: `<script defer src="clockwise-touch.js"></script><script defer src="clockwise-app.js"></script>`

* `clockwise-touch.js`: fingers can grab the pets in front of the app window (and everywhere, before Clockwise 2.9)
* `clockwise-app.js`: the Clockwise app as a window with a taskbar button; also takes Websim's logo off the page
* `clockwise-commands.js`: terminal commands for everyone, `friend gurt` and so on
* `clockwise.js`: goes in `clockwise/`; the 4.8 release's own, started by the page's loader
* `clockwise-cache.js`: the size and SHA-256 of the 4.8 `clockwise.wasm`
* `clockwise-status.js`: the page's loader; joins `clockwise/engine-4.8-0.bin` to `-12.bin` (clockwise.wasm in 13 pieces, an upload holds 8 MB)
