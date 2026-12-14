# BetterWhoAmi

A lightweight C implementation of the Unix `whoami` command for Linux that prints your effective username alongside your full name (extracted from the GECOS field).

```text
\$ whoami
jdoe (Jane Doe)
```

## Prerequisites

* **GCC** (or any C11-compatible compiler)
* **GNU Make**

On Fedora:
```bash
sudo dnf install gcc make
```

## Build & Install

### 1. Clone the repository
```bash
git clone git@github.com:eetsucodes/BetterWhoAmi.git
cd BetterWhoAmi
```

### 2. Compile
```bash
make
```

### 3. Install

#### Option 1: User-local install (Recommended — no `sudo` required)
Installs the binary to `~/.local/bin/whoami` and the man page to `~/.local/share/man/man1/whoami.1`:
```bash
make install
```
*(If your shell still runs the system `/usr/bin/whoami`, run `hash -r` or open a new terminal session.)*

#### Option 2: System-wide install
Installs the binary to `/usr/local/bin/whoami` and the man page to `/usr/local/share/man/man1/whoami.1`:
```bash
sudo make install PREFIX=/usr/local
```

## Usage

Run `whoami` from your terminal:
```bash
whoami
```

View the manual page:
```bash
man whoami
```

## Updating Your Full Name

`BetterWhoAmi` reads your full name from your Linux account's GECOS field. To set or update your full name:
```bash
chfn -f "Your Full Name"
```

## Uninstall

To remove the installed binary and man page:

* **User-local install:**
  ```bash
  make uninstall
  ```
* **System-wide install:**
  ```bash
  sudo make uninstall PREFIX=/usr/local
  ```

To clean local build artifacts:
```bash
make clean
```

