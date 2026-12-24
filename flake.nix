{
  description = "LordHerdier's QMK keymap for the GMMK2 P96 ANSI, built against upstream qmk_firmware";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    # Upstream QMK (master), including submodules. Bump with: nix flake update qmk_firmware
    qmk_firmware = {
      url = "git+https://github.com/qmk/qmk_firmware?submodules=1";
      flake = false;
    };
    # Pascal Getreuer's community modules (keymap.json uses getreuer/select_word)
    getreuer_modules = {
      url = "github:getreuer/qmk-modules";
      flake = false;
    };
  };

  outputs = { self, nixpkgs, qmk_firmware, getreuer_modules }:
    let
      system = "x86_64-linux";
      pkgs = nixpkgs.legacyPackages.${system};
      keyboard = "gmmk/gmmk2/p96/ansi";
      keymap = "lordherdier";
      target = "gmmk_gmmk2_p96_ansi_${keymap}";
      keymapDir = "keyboards/${keyboard}/keymaps/${keymap}";

      firmware = pkgs.stdenv.mkDerivation {
        name = "${target}-firmware";
        src = qmk_firmware;
        nativeBuildInputs = [ pkgs.qmk pkgs.gcc-arm-embedded pkgs.gnumake pkgs.git ];
        dontConfigure = true;
        dontFixup = true;
        buildPhase = ''
          export HOME=$TMPDIR SKIP_GIT=yes SKIP_VERSION=yes
          chmod -R u+w .
          rm -rf modules/getreuer
          cp -r ${getreuer_modules} modules/getreuer
          chmod -R u+w modules/getreuer
          mkdir -p ${keymapDir}
          cp -r ${self}/. ${keymapDir}/
          chmod -R u+w ${keymapDir}
          qmk compile -e SKIP_GIT=yes -kb ${keyboard} -km ${keymap}
        '';
        installPhase = ''
          mkdir -p $out
          cp ${target}.bin $out/
        '';
      };
    in {
      packages.${system} = { default = firmware; inherit firmware; };

      apps.${system}.flash = {
        type = "app";
        program = toString (pkgs.writeShellScript "flash" ''
          set -e
          # GMMK2 P96 uses the WB32 DFU bootloader. Enter it by unplugging the
          # keyboard, holding Esc (or the reset key), and plugging it back in.
          # Download and reset must be separate invocations: passing --reset
          # together with --download makes the updater skip the write and only
          # reboot the board (it still prints "Reset device completed!").
          updater=${pkgs.wb32-dfu-updater}/bin/wb32-dfu-updater_cli
          $updater --toolbox-mode --dfuse-address 0x08000000 --download ${firmware}/${target}.bin
          $updater --reset
        '');
      };

      devShells.${system}.default = pkgs.mkShell {
        packages = [ pkgs.qmk pkgs.gcc-arm-embedded pkgs.wb32-dfu-updater pkgs.gnumake pkgs.git ];
      };
    };
}
