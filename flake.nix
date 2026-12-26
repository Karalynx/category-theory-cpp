{
  description = "Development environment for the project";

  inputs = {
    nixpkgs.url = "https://channels.nixos.org/nixpkgs-unstable/nixexprs.tar.xz";
    flake-utils.url  = "github:numtide/flake-utils";
  };

  outputs = { self, nixpkgs, flake-utils, ... }:
    flake-utils.lib.eachDefaultSystem (system:
      let
        pkgs = import nixpkgs {
          inherit system;
        };
      in { 
        devShells.default = pkgs.mkShell {
          buildInputs = with pkgs; [
            clang-tools
            lean
          ];
        };
      }
    );
}