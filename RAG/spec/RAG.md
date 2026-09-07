# RAG Specification

**RAG — Rainfall Audio Graph**

RAG is the project and graph format used by the Rainfall audio authoring
environment.

RAG provides higher-level abstractions for constructing audio systems which
can be lowered into RAIL.

RAG is an open and documented format, but is not part of the RAIL execution
standard.

## 1. Goals

RAG is designed to:

- Represent editable audio graphs.
- Provide reusable groups and abstractions.
- Store project information required by authoring tools.
- Allow arbitrary metadata.
- Compile into RAIL.

## 2. Graph Model

A RAG project consists primarily of:

- Nodes
- Ports
- Connections
- Parameters
- Groups
- Metadata

Example:

    Oscillator
         |
         v
      Phaser
         |
         v
      Output

Nodes may represent RAIL operations or higher-level abstractions composed
from multiple operations.

## 3. Nodes

A node represents an operation or reusable graph component.

Nodes may expose:

- Inputs
- Outputs
- Parameters
- Metadata

A high-level node does not need to correspond to a single RAIL operation.

For example, a `ParticleBeatGenerator` node may internally contain hundreds
of operations while appearing as a single node to the user.

## 4. Groups

Multiple nodes may be combined into reusable groups.

Groups may expose their own inputs, outputs, and parameters.

Groups that affect the structure or behavior of the resulting program are
semantic parts of the RAG graph.

Purely visual grouping should be represented as metadata.

## 5. Metadata

RAG objects may contain metadata.

Metadata may contain editor-specific information such as:

    position
    size
    color
    comments
    collapsed state

Metadata MUST NOT change the computational meaning of a graph.

Unknown metadata should be ignored by implementations that do not understand
it.

## 6. Serialization

RAG files use JSON as their primary serialization format.

The exact structure of a RAG file is defined by the RAG schema.

RAG files use the `.rag` file extension.

## 7. Compilation

RAG graphs may be lowered into RAIL programs.

During lowering:

    RAG nodes
        ↓
    RAG groups/subgraphs
        ↓
    RAIL operations
        ↓
    .rail

Editor-only metadata does not affect the generated RAIL program.

## 8. RAIL Relationship

RAG depends on concepts defined by RAIL, including its types and operations.

RAIL does not depend on RAG.

The intended dependency relationship is:

    Rainfall Editor
          ↓
         RAG
          ↓
         RAIL
          ↓
        Backend