# RAIL Specification

**RAIL — Realtime Audio Intermediate Language**

RAIL is a portable intermediate language for describing realtime audio
generation and processing.

RAIL programs consist of typed values and operations which may be interpreted,
compiled, or translated to a target execution backend.

Possible backends include CPUs, GPUs, dedicated DSP hardware, and other
audio-processing hardware.

## 1. Goals

RAIL is designed to be:

- Portable between execution backends.
- Suitable for realtime execution.
- Independent of any specific editor or authoring environment.
- Capable of deterministic execution where required.
- Simple to validate before execution.

## 2. Program Model

A RAIL program consists of:

- Values
- Types
- Operations
- State
- Inputs
- Outputs

Operations consume zero or more values and produce zero or more values.

Example:

    a = LOAD 0.5
    b = LOAD 2.0
    c = MUL a b
    EXPORT c

The textual representation above is illustrative and does not define the
binary representation of RAIL.

## 3. Types

RAIL defines both implementation-dependent and explicitly represented
numeric types.

Initial types:

    real
    f32
    f64
    i32
    u32
    bool

`real` represents a backend-selected numeric representation.

`f32` represents IEEE 754 binary32.

`f64` represents IEEE 754 binary64.

Additional types may be introduced by later versions of the specification.

## 4. Operations

RAIL defines a standardized set of operations.

Operations may include primitive operations:

    ADD
    SUB
    MUL
    DIV
    LOAD
    CONVERT
    DELAY
    EXPORT

RAIL may also define higher-level operations where preserving their semantic
meaning allows more efficient backend implementations:

    PHASER
    BIQUAD
    FFT
    RESAMPLE

A backend may implement an operation directly or lower it into simpler
operations, provided the required semantics are preserved.

The complete operation set is defined in `opcodes.md`.

## 5. State

Operations may contain persistent state.

State persists between processing steps but is owned and managed by the RAIL
execution environment.

RAIL programs do not directly access arbitrary host memory.

## 6. Inputs and Outputs

A RAIL program may expose zero or more inputs and outputs.

Outputs are not inherently associated with physical speakers or audio devices.
The host environment determines how exposed inputs and outputs are connected.

## 7. Execution

RAIL does not require a particular execution strategy.

A conforming implementation may:

- Interpret RAIL.
- JIT compile RAIL.
- Compile RAIL ahead of time.
- Translate RAIL into another intermediate representation.
- Map RAIL operations onto dedicated hardware.

The observable behavior of the program must follow the semantics defined by
this specification.

## 8. RAG Relationship

RAIL is independent of RAG.

RAG is one possible high-level authoring format capable of producing RAIL.

A RAIL implementation does not need to understand RAG.