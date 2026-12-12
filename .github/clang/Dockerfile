# The GCC cross-compiler image from toolchain.yml plus clang 19 as the compiler.
# The GNU cross binutils and gcc 13 (libstdc++, libgcc) in /tools/cross-tools-<arch>
# stay: configure --use-clang links with them and builds against gcc's syslibs.
#
# The base is Debian bookworm, whose main archive carries clang-19. The version is
# pinned so the image changes only when this file does; a bookworm point release
# that replaces it makes the build fail here, loudly, rather than drift.
ARG OWNER=renkuos
ARG ARCH=x86_64
ARG BUILDTOOLS_REV
FROM ghcr.io/${OWNER}/cross-compiler:${ARCH}-${BUILDTOOLS_REV}
ARG CLANG_VERSION=1:19.1.7-3~deb12u1
RUN apt-get update \
 && apt-get install -y --no-install-recommends \
      "clang-19=${CLANG_VERSION}" "llvm-19=${CLANG_VERSION}" \
 && ln -sf /usr/bin/clang-19 /usr/local/bin/clang \
 && ln -sf /usr/bin/clang++-19 /usr/local/bin/clang++ \
 && clang --version \
 && rm -rf /var/lib/apt/lists/*
