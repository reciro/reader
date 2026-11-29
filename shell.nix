{
  pkgs ? import <nixpkgs> { },
}:

pkgs.mkShell {
  packages = with pkgs; [
    fish

    gcc
    gnumake
    clang-tools

    inotify-tools
  ];
  shellHook = ''
    exec ${pkgs.fish}/bin/fish
  '';
}
