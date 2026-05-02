{
  inputs.nixpkgs.url = "nixpkgs/nixos-25.11";
  outputs = {self, nixpkgs }:
  let
    pkgs = nixpkgs.legacyPackages.x86_64-linux;
  in {
    devShells.x86_64-linux.default = pkgs.mkShell {
      packages = with pkgs; [
          gnumake
          cmake
          gcc
          gdb
          raylib
        ];
      shellHook = ''
        fish
        '';
    };
    packages.x86_64-linux.defaultpkgs.mkDerivation = {
      name = "";
      src = ./.;
      buildInputs = [];
      nativeBuildInputs = [];
      buildPhase = ''

      '';
      installPhase = ''

      '';
    };
  };
}
