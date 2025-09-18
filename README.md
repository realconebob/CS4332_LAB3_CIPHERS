# Columnar and Product Cipher Lab EXTRA CREDIT

**EASY:** For 1% on top of your earned points in the course, **implement a product cipher** in your favorite language. It must be your own work and should not contain any pieces of code from online sources, or be AI-generated. For more details of the extra credit option, please contact TA / instructor.

***HARD:*** For 5% extra credit in the course, implement a multi-round product cipher for encryption and decryption. Use the encryption and padding scheme described in the lab manual.

For full credit, your implementation must meet the following requirements:

1. The code should read the Vigenere key and input text from a file and write the output into another file.
2. Input and key should not be limited to alphanumeric only. In other words, your code should work with any binary input as plaintext or key.
3. Mode (encode/decode), vigenere key path file, input path file, output path file, columnar dimension, and round number should be read as command line parameters.

For example:

```bash
product.py encode /users/home/key.txt /home/input.txt /home/encode.txt 4 2
```

should encrypt the input.txt file with key.txt, and a columnar matrix of 4X4, and it will run for two rounds.

If you use any other language than C, C++, Java or Python, please write thorough documentation so that someone who does not know the language can have a basic understanding of your code.

If your code meets all the requirements, you’ll get full extra credit which will be added to your grade at the end of the semester. If not all requirements are followed, you might not get all 5%.

## Submitting your Extra Credit Project

Push your code into <https://github.umn.edu/> and add TA and instructor as a collaborator. If you don’t know how to use git, please follow the instructions in this document:
When you push your code and it is ready to be graded, please email your TA.

# Project Notes

## BUILDING

Because of my use of GNU macros, this can only build with a system that supports them. I'm running this on linux mint. Here's my `/etc/os-release`:

```text
NAME="Linux Mint"
VERSION="21.3 (Virginia)"
ID=linuxmint
ID_LIKE="ubuntu debian"
PRETTY_NAME="Linux Mint 21.3"
VERSION_ID="21.3"
HOME_URL="https://www.linuxmint.com/"
SUPPORT_URL="https://forums.linuxmint.com/"
BUG_REPORT_URL="http://linuxmint-troubleshooting-guide.readthedocs.io/en/latest/"
PRIVACY_POLICY_URL="https://www.linuxmint.com/"
VERSION_CODENAME=virginia
UBUNTU_CODENAME=jammy
```

This should build on any typical linux system, but maybe not. If not, shoot me an email

Also, I wrote a `Makefile`

The main program is built via

- `make`
- `make all`
- `make main`

tests can be built and ran via

- `make t`
- `make test`

Valgrind can be ran on main via

- `make v`
- `make val`
- `make valgrind`

Doxygen documentation can be generated via

- `make docs`
