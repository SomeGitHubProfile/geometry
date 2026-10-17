# Architecture Contract

## 1. Domain

Domain contains computational geometry types, algorithms and
algorithm-specific data structures.

Domain may depend on the C++ standard library and other Domain
components when required.

Domain must not depend on Qt, Application, Presentation or UI.

## 2. Application

Application coordinates application use cases and depends on Domain.

Application must not depend on Qt or concrete UI implementations.

## 3. Presentation

Presentation uses the MVP pattern with Passive View.

Presenters coordinate user interactions and use Application services.
View contracts must not expose Qt types.

Presentation must not depend on Qt widgets or OpenGL.

## 4. UI

UI implements View contracts using Qt.

Qt-specific event handling, widgets, painting and OpenGL rendering
belong to this layer.

Computational geometry algorithms must remain outside UI.

## 5. Composition Root

The Composition Root creates concrete objects, injects dependencies
and registers application tabs.

It is the designated place where concrete implementations are wired
together.

## 6. Dependency direction

Dependencies point inward:

UI → Presentation → Application → Domain

The Composition Root may depend on all required application components
to assemble the executable.

Domain must remain independently buildable.

## 7. Testing

All handwritten production code is in the scope of automated testing.

Coverage reports must include project production code and exclude
generated code and third-party implementation code.

Coverage and behavioral correctness are separate requirements.

## 8. Local toolchains

Absolute paths to local compilers, Qt installations and IDE tools
must not be committed.

Local machine-specific settings belong in ignored user configuration.

Shared project configuration must remain portable across Windows,
Linux and macOS.
