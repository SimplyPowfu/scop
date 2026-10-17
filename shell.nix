{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  nativeBuildInputs = with pkgs; [
    gcc
    cmake
    gnumake
    pkg-config
  ];

  buildInputs = with pkgs; [
    qt6.qtbase
    mesa
    libxkbcommon
    libGL
  ];

  shellHook = ''
    export MESA_PATH="${pkgs.mesa}"
    export LIBGL_DRIVERS_PATH="$MESA_PATH/lib/dri"
    export LD_LIBRARY_PATH="$MESA_PATH/lib''${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
    export LIBGL_ALWAYS_SOFTWARE=1
    export MESA_LOADER_DRIVER_OVERRIDE=llvmpipe
    export QT_XCB_GL_INTEGRATION=xcb_egl

    echo "=== Ambiente scop pronto ==="
  '';
}