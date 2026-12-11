# Claude Code Guide

@AGENTS.md

## Altarbound Notes

This repository is a pinned dependency of the Altarbound client in the parent `client_workspace`. Keep Altarbound-specific code out of the engine. After an engine change, run `engine_tests` here and rebuild the client and run its `ctest` from the parent. Publish the engine commit before staging its pointer in `client_workspace`.
