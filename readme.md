# 📚 Clibc

<p align="center">
  <img src="assets/mascot.png" width="100" alt="Clibc Mascot"/>
</p>

<h3 align="center">A C standard library, built from scratch.</h3>

<p align="center">
  <i>Closer to the metal. Further from the abstractions.</i>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/language-C-blue?style=for-the-badge&logo=c&logoColor=white" alt="C"/>
  <img src="https://img.shields.io/badge/assembly-x86--64-informational?style=for-the-badge" alt="Assembly"/>
  <img src="https://img.shields.io/badge/status-WIP-orange?style=for-the-badge" alt="Work in Progress"/>
  <img src="https://img.shields.io/badge/license-BSD--2--Clause-blue?style=for-the-badge" alt="BSD 2-Clause"/>
</p>

---

# Introduction

Clibc is a minimal C library developed as part of **Civitas Linux**.

Its goal is to explore the foundations of a C runtime by implementing essential low-level functionality from scratch. From program initialization to memory management and system calls, Clibc focuses on understanding the mechanisms behind the abstractions that make C programs work.

No unnecessary layers. No magic. Just C, assembly, memory, and syscalls.

> Understand the machine by building the software that talks to it.

# Features

- Runtime initialization (`crt0.S`)
- Low-level system call interface
- String manipulation utilities
- Memory allocation
- System-level interfaces