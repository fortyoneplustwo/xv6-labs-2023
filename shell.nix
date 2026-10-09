{ pkgs ? import <nixpkgs> {} }:

let
  # Bare-metal RISC-V cross toolchain - closest match to riscv64-linux-gnu-gcc
  # for xv6 purposes (no libc assumptions, matches what xv6's Makefile expects)
  riscvPkgs = pkgs.pkgsCross.riscv64-embedded;
in
pkgs.mkShell {
  buildInputs = [
    pkgs.git
    pkgs.gnumake
    pkgs.gdb                 # nixpkgs gdb is built multiarch by default
    pkgs.qemu                # full qemu includes qemu-system-riscv32/riscv64
    pkgs.python3
    riscvPkgs.buildPackages.gcc
    riscvPkgs.buildPackages.binutils
  ];

  shellHook = ''
    echo "xv6 riscv dev shell"
    echo "toolchain prefix: riscv64-none-elf-"
    export TOOLPREFIX=riscv64-none-elf-
  '';
}
