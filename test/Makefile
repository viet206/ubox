
# ============================================================
# UBOX - STRICT C99 BUILD SYSTEM
#
# Compilers:
#   GCC   >= 9
#   Clang >= 9
#
# Usage:
#   make CC=gcc
#   make CC=clang
#   make CC=gcc info
#   make CC=clang info
#   make clean
#
# Policy:
#   - ISO C99
#   - No GNU extensions
#   - No C90/C11/C++ compatibility warnings
#   - Compiler-specific warning profiles
#   - Automatic unsupported-flag filtering
#   - Warnings treated as errors
# ============================================================

.DEFAULT_GOAL := all

CC = gcc

SRC_DIR = ../src
TARGET = ubox.o

OPTFLAGS ?= -O3
CSTD = -std=c99

# ============================================================
# COMPILER DETECTION
# ============================================================

COMPILER_FAMILY := $(shell \
        printf '\n' | $(CC) -dM -E -x c - 2>/dev/null | \
        grep -q '__clang__' && printf clang || \
        (printf '\n' | $(CC) -dM -E -x c - 2>/dev/null | \
        grep -q '__GNUC__' && printf gcc || printf unknown) \
)

ifeq ($(COMPILER_FAMILY),unknown)
$(error Unsupported compiler: $(CC))
endif

ifeq ($(COMPILER_FAMILY),gcc)
COMPILER_NAME = GCC
else ifeq ($(COMPILER_FAMILY),clang)
COMPILER_NAME = Clang
endif

# ============================================================
# SOURCE FILES
# ============================================================

SRCS = $(wildcard $(SRC_DIR)/*.c)
HEADERS = $(wildcard $(SRC_DIR)/*.h)

# ============================================================
# BASE FLAGS
# ============================================================

BASE_FLAGS = \
        $(CSTD) \
        $(OPTFLAGS) \
        -pedantic-errors \
        -fno-common

# ============================================================
# SECURITY HARDENING
# ============================================================

SECURITY_FLAGS = \
        -fstack-protector-strong \
        -D_FORTIFY_SOURCE=3

# ============================================================
# COMMON WARNINGS
# GCC + CLANG
# ============================================================

WARN_COMMON = \
        -Wall \
        -Wextra \
        -Wpedantic \
        -Wformat=2 \
        -Wformat-security \
        -Wformat-nonliteral \
        -Wformat-zero-length \
        -Wformat-y2k \
        -Warray-bounds \
        -Wzero-length-bounds \
        -Wstringop-overflow \
        -Wstringop-overread \
        -Wstringop-truncation \
        -Walloc-zero \
        -Wnonnull \
        -Wnonnull-compare \
        -Wnull-dereference \
        -Waddress \
        -Waddress-of-packed-member \
        -Wpointer-arith \
        -Wpointer-compare \
        -Wpointer-sign \
        -Wpointer-to-int-cast \
        -Wint-to-pointer-cast \
        -Wcast-align \
        -Wcast-qual \
        -Wwrite-strings \
        -Wrestrict \
        -Wstrict-aliasing \
        -Wsizeof-pointer-memaccess \
        -Wsizeof-pointer-div \
        -Wmemset-elt-size \
        -Wmemset-transposed-args \
        -Wframe-larger-than=4096 \
        -Wstack-protector \
        -Wsequence-point \
        -Wlogical-not-parentheses \
        -Wparentheses \
        -Wtautological-compare \
        -Wtype-limits \
        -Wempty-body \
        -Wmisleading-indentation \
        -Wmultistatement-macros \
        -Wswitch \
        -Wswitch-enum \
        -Wswitch-default \
        -Wimplicit-fallthrough \
        -Wduplicated-cond \
        -Wduplicated-branches \
        -Winfinite-recursion \
        -Wreturn-type \
        -Wreturn-local-addr \
        -Wclobbered \
        -Winit-self \
        -Wbool-operation \
        -Wint-in-bool-context \
        -Wenum-compare \
        -Wenum-conversion \
        -Wshift-count-negative \
        -Wshift-count-overflow \
        -Wshift-negative-value \
        -Woverflow \
        -Wdiv-by-zero \
        -Wfloat-equal \
        -Wfloat-conversion \
        -Wconversion \
        -Wsign-conversion \
        -Wdouble-promotion \
        -Wsign-compare \
        -Wabsolute-value \
        -Wbad-function-cast \
        -Wchar-subscripts \
        -Wint-conversion \
        -Wstrict-prototypes \
        -Wmissing-prototypes \
        -Wmissing-declarations \
        -Wold-style-definition \
        -Wold-style-declaration \
        -Wimplicit-function-declaration \
        -Wincompatible-pointer-types \
        -Wcast-function-type \
        -Wnested-externs \
        -Wredundant-decls \
        -Wduplicate-decl-specifier \
        -Wmissing-braces \
        -Wmissing-field-initializers \
        -Wattributes \
        -Wignored-attributes \
        -Wdiscarded-qualifiers \
        -Wignored-qualifiers \
        -Wmain \
        -Wunused \
        -Wunused-variable \
        -Wunused-function \
        -Wunused-parameter \
        -Wunused-but-set-variable \
        -Wunused-but-set-parameter \
        -Wunused-label \
        -Wunused-value \
        -Wunused-result \
        -Wunused-const-variable \
        -Wunused-local-typedefs \
        -Wshadow \
        -Wuninitialized \
        -Wmaybe-uninitialized \
        -Wunreachable-code

# ============================================================
# GCC-SPECIFIC WARNINGS
# ============================================================

WARN_GCC = \
        -Wformat-overflow=2 \
        -Wformat-truncation=2 \
        -Wformat-signedness \
        -Wuse-after-free=3 \
        -Wdangling-pointer=2 \
        -Wfree-nonheap-object \
        -Wmismatched-dealloc \
        -Wstringop-overflow=4 \
        -Walloc-size \
        -Walloca \
        -Wvla-larger-than=4096 \
        -Walloca-larger-than=4096 \
        -Wstack-usage=4096 \
        -Wjump-misses-init \
        -Wenum-int-mismatch \
        -Wstrict-overflow=5 \
        -Warith-conversion \
        -Wtraditional-conversion \
        -Wsizeof-array-argument \
        -Warray-parameter=2 \
        -Wattribute-alias \
        -Wsuggest-attribute=const \
        -Wsuggest-attribute=pure \
        -Wsuggest-attribute=malloc \
        -Wsuggest-attribute=noreturn \
        -Wsuggest-attribute=format \
        -Wsuggest-final-types \
        -Wsuggest-final-methods \
        -Wvector-operation-performance \
        -Wopenmp-simd \
        -Wodr \
        -Wlto-type-mismatch \
        -Wdate-time

# ============================================================
# CLANG-SPECIFIC WARNINGS
# ============================================================

WARN_CLANG = \
        -Wcomma \
        -Wfor-loop-analysis \
        -Wunsequenced \
        -Wconstant-logical-operand \
        -Wlogical-op-parentheses \
        -Wbitwise-instead-of-logical \
        -Wundefined-bool-conversion \
        -Wliteral-conversion \
        -Wliteral-range \
        -Wfloat-overflow-conversion \
        -Wfloat-zero-conversion \
        -Wcharacter-conversion \
        -Wunicode \
        -Wunicode-homoglyph \
        -Wunicode-whitespace \
        -Wunicode-zero-width \
        -Wzero-length-array \
        -Wunaligned-access \
        -Wvoid-ptr-dereference \
        -Wfortify-source \
        -Wformat-insufficient-args \
        -Wformat-invalid-specifier \
        -Wexcess-initializers \
        -Wsizeof-array-argument \
        -Wsizeof-array-decay \
        -Warray-parameter \
        -Wunneeded-internal-declaration \
        -Wthread-safety \
        -Wdocumentation \
        -Wunsafe-buffer-usage \
        -Wshorten-64-to-32 \
        -Wimplicit-int-conversion \
        -Wimplicit-int-float-conversion \
        -Wimplicit-float-conversion \
        -Wconstant-conversion \
        -Wbitfield-constant-conversion \
        -Wsigned-bitfield \
        -Wmissing-variable-declarations \
        -Wmissing-parameter-name \
        -Wparameter \
        -Wcast-function-type-strict

# ============================================================
# GCC STATIC ANALYZER
# ============================================================

ANALYZER_GCC = \
        -fanalyzer \
        -Wanalyzer-too-complex \
        -Wanalyzer-symbol-too-complex \
        -Wanalyzer-use-after-free \
        -Wanalyzer-double-free \
        -Wanalyzer-null-dereference \
        -Wanalyzer-null-argument \
        -Wanalyzer-possible-null-argument \
        -Wanalyzer-malloc-leak \
        -Wanalyzer-mismatching-deallocation \
        -Wanalyzer-file-leak \
        -Wanalyzer-double-fclose \
        -Wanalyzer-fd-leak \
        -Wanalyzer-out-of-bounds \
        -Wanalyzer-possible-null-dereference \
        -Wanalyzer-tainted-allocation-size \
        -Wanalyzer-tainted-array-index \
        -Wanalyzer-tainted-divisor \
        -Wanalyzer-tainted-offset \
        -Wanalyzer-tainted-size

# ============================================================
# CLANG STATIC ANALYZER
# ============================================================

# Clang static analyzer is run separately through the
# analyze target. It is not a normal compilation warning.

# ============================================================
# COMPILER PROFILE SELECTION
# ============================================================

ifeq ($(COMPILER_FAMILY),gcc)

COMPILER_FLAGS = \
        $(WARN_GCC) \
        $(ANALYZER_GCC)

else ifeq ($(COMPILER_FAMILY),clang)

COMPILER_FLAGS = \
        $(WARN_CLANG)

endif

# ============================================================
# AUTOMATIC FLAG VALIDATION
#
# Each flag is tested independently.
# Unsupported flags are excluded.
# ============================================================

CANDIDATE_FLAGS = \
        $(WARN_COMMON) \
        $(COMPILER_FLAGS)

define detect_flags
$(shell \
        for flag in $(1); do \
                if printf 'int main(void) { return 0; }\n' | \
                        $(CC) $(BASE_FLAGS) -Werror "$$flag" \
                        -x c -fsyntax-only - \
                        >/dev/null 2>&1; then \
                        printf '%s ' "$$flag"; \
                fi; \
        done \
)
endef

SUPPORTED_COMMON := $(call detect_flags,$(WARN_COMMON))
SUPPORTED_COMPILER := $(call detect_flags,$(COMPILER_FLAGS))

# ============================================================
# TURN OFF SOME FLAGS
# ============================================================

TURNOFF_FLAGS := -Wno-suggest-attribute=pure

# ============================================================
# FINAL STRICT FLAGS
# ============================================================

STRICT_FLAGS = \
        $(BASE_FLAGS) \
        $(SECURITY_FLAGS) \
        $(SUPPORTED_COMMON) \
        $(SUPPORTED_COMPILER) \
        $(TURNOFF_FLAGS) \
        -Werror \
        -Wfatal-errors \
        -fmax-errors=0

# ============================================================
# BUILD
# ============================================================

.PHONY: all clean info analyze

all: $(TARGET) ubox.h

$(TARGET): $(SRCS) $(HEADERS)
	$(CC) $(STRICT_FLAGS) -r $(SRCS) -o $@

ubox.h: $(SRC_DIR)/ubox.h
	cp $< $@

# ============================================================
# CLANG STATIC ANALYSIS
# ============================================================

ifeq ($(COMPILER_FAMILY),clang)

analyze:
	$(CC) $(BASE_FLAGS) $(SECURITY_FLAGS) \
		$(SUPPORTED_COMMON) $(SUPPORTED_COMPILER) \
		-Werror --analyze $(SRCS)

else

analyze:
	$(CC) $(STRICT_FLAGS) -fanalyzer -fsyntax-only $(SRCS)

endif

# ============================================================
# INFORMATION
# ============================================================

info:
	@echo "=========================================="
	@echo " UBOX STRICT C99 BUILD CONFIGURATION"
	@echo "=========================================="
	@echo "Compiler       : $(COMPILER_NAME)"
	@echo "Compiler path  : $(CC)"
	@echo "C standard     : $(CSTD)"
	@echo "Optimization   : $(OPTFLAGS)"
	@echo
	@echo "Security flags:"
	@echo "$(SECURITY_FLAGS)"
	@echo
	@echo "Common warnings:"
	@echo "$(SUPPORTED_COMMON)"
	@echo
	@echo "Compiler-specific warnings:"
	@echo "$(SUPPORTED_COMPILER)"
	@echo
	@echo "Total common flags:"
	@echo "$(words $(SUPPORTED_COMMON))"
	@echo
	@echo "Total compiler-specific flags:"
	@echo "$(words $(SUPPORTED_COMPILER))"
	@echo
	@echo "Total warning flags:"
	@echo "$(words $(SUPPORTED_COMMON) $(SUPPORTED_COMPILER))"
	@echo "=========================================="

# ============================================================
# CLEAN
# ============================================================

clean:
	rm -f $(TARGET) ubox.h
	rm -f *.plist
