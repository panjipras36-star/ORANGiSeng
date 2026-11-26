# ORANGiSeng

### A lightweight static file analyzer written in C.

Ever wondered what's actually inside a file, beyond its name and extension?

That's what **ORANGiSeng** is all about.

ORANGiSeng is a small command-line tool built with C to explore file contents, identify file types through magic bytes, extract readable strings, and calculate SHA-256 hashes.

It started as a hands-on project to learn more about C programming, binary file handling, and the basics of static analysis in cybersecurity.

Nothing too fancy. Just learning, building, testing, and improving.

---

## What Can It Do?

Here are the features currently available in ORANGiSeng v1.0:

- **File Information** — Check the size of a file.
- **Magic Byte Detection** — Read file signatures to identify file formats.
- **File Type Identification** — Recognize PDF, PNG, JPEG, ELF, and ZIP files.
- **Extension Checker** — Compare a file's actual signature with its extension.
- **Strings Extraction** — Extract readable ASCII strings from binary files.
- **SHA-256 Hashing** — Generate SHA-256 hashes using OpenSSL.
- **Binary File Reading** — Read files in binary mode without executing them.

## 🛠️ Supported File Formats

| Format | Magic Bytes               |
| ------ | ------------------------- |
| PDF    | `25 50 44 46`             |
| PNG    | `89 50 4E 47 0D 0A 1A 0A` |
| JPEG   | `FF D8 FF`                |
| ELF    | `7F 45 4C 46`             |
| ZIP    | `50 4B 03 04`             |

The current version uses basic magic-byte matching. It doesn't validate the entire internal structure of a file.

## Getting Started

### Requirements

You'll need:

- Linux
- GCC
- Git
- OpenSSL development libraries

On Ubuntu, install the required packages:

```bash
sudo apt update
sudo apt install gcc git libssl-dev
```

### Clone the Repository

```bash
git clone https://github.com/panjipras36-star/ORANGiSeng.git
```

Move into the project directory:

```bash
cd ORANGiSeng
```

### Compile

Build the program with GCC:

```bash
gcc -Wall -Wextra main.c -o main -lcrypto
```

### Run

```bash
./main
```

Enter the file path when prompted.

For example:

```text
Enter file path: /bin/ls
```

That's it! ORANGiSeng will start analyzing the file.

## 👀 Example Output

Here's an example of analyzing `/bin/ls`:

```text
ORANGiSeng v1.0
Suspicious file analyzer

File path: /bin/ls
[+] File successfully opened.
[+] File Size: 142312 bytes
[+] Bytes Read: 8
[+] File Signature: 7F 45 4C 46 02 01 01 00
[+] Detected File Type: ELF
[+] Extension Status: NO EXTENSION

[+] Extracted Strings:
----------------------------------
/lib64/ld-linux-x86-64.so.2
__libc_start_main
__cxa_finalize
strcmp
malloc
----------------------------------
[+] Total Strings Displayed: 30

[+] SHA-256: 2726eb35864608ff34969fbf45ef4afcbba95eefed5ce5653c9c0124c4cd26cf

[+] Analysis completed.
```

*The extracted strings above are illustrative. Actual output may vary.*

## What Have We Tested?

During development, ORANGiSeng was tested with several file samples:

| Test                      | Result                                     |
| ------------------------- | ------------------------------------------ |
| Linux `/bin/ls`           | Successfully identified as ELF             |
| PDF sample                | Successfully identified as PDF             |
| PNG sample                | Successfully identified as PNG             |
| JPEG sample               | Successfully identified as JPEG            |
| ZIP sample                | Successfully identified as ZIP             |
| EICAR test file           | Successfully extracted its readable string |
| ELF renamed to `fake.pdf` | Detected an extension mismatch             |

These tests helped verify the basic functionality of the tool.

## Under the Hood

ORANGiSeng uses standard C functions and OpenSSL.

A few things used in this project:

| Function / Library | Purpose                    |
| ------------------ | -------------------------- |
| `fopen()`          | Open files                 |
| `fread()`          | Read binary data           |
| `fseek()`          | Move the file position     |
| `ftell()`          | Get file size              |
| `memcmp()`         | Compare magic bytes        |
| `fgetc()`          | Read individual characters |
| `isprint()`        | Check printable characters |
| `strcasecmp()`     | Compare file extensions    |
| OpenSSL EVP        | Calculate SHA-256 hashes   |

For hashing, the project uses OpenSSL's EVP interface rather than the older low-level SHA-256 functions.

## ⚠️ Current Limitations

ORANGiSeng is still a small project, so there are things it doesn't do yet.

- Only five basic file signatures are supported.
- ZIP detection uses a basic signature check.
- Strings extraction displays a maximum of 30 strings.
- Each extracted string is limited to 255 characters.
- Dedicated UTF-16 string extraction is not implemented.
- It doesn't perform dynamic or behavioral analysis.
- It cannot determine whether a file is definitely malicious or safe.

An extension mismatch is simply something worth investigating, not proof of malware.

## What's Next?

This is just the beginning. Some ideas for future versions include:

- Improved strings extraction.
- Command-line argument support.
- Suspicious indicator detection.
- YARA rules integration.
- File entropy analysis.
- PE file analysis.
- Support for more file formats.

These are ideas for future releases, not features currently available in v1.0.

## 🤝 Want to Improve It?

Feel free to explore the code, fork the repository, experiment with it, or suggest improvements.

ORANGiSeng is an open-source learning project, and contributions are welcome!

## License

This project is released under the MIT License.

You're free to use, modify, and share it under the terms of that license.

## Disclaimer

ORANGiSeng is an educational project made for learning and experimenting with basic static file analysis.

It is not an antivirus or a malware detection engine. Its results are informational and should not be treated as a definitive security verdict.

---

**Built by Panji Pras**

[GitHub Profile](https://github.com/panjipras36-star)
