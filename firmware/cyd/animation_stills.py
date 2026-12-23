"""PlatformIO pre-build for the two private still sprites only."""
import runpy

Import("env")
runpy.run_path(env.subst("$PROJECT_DIR/animation_pack.py"))["stills"]()
