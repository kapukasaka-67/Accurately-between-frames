# Input Buffer (Geode)
Untested source. Build steps:
1. Install Geode CLI + SDK, then `geode sdk update`.
2. Put your SDK version in mod.json ("geode") - `geode new` in a scratch folder shows the right one.
3. Add a logo.png (336x336) next to mod.json.
4. `geode build` -> produces yourname.input-buffer.geode
   Or push to GitHub and let the Actions workflow build Windows/macOS/Android.
