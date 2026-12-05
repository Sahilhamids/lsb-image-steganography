<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:0f2027,50:203a43,100:2c5364&height=220&section=header&text=LSB%20Image%20Steganography&fontSize=44&fontColor=00f5d4&animation=fadeIn&fontAlignY=38&desc=Hide%20secrets%20in%20plain%20sight&descAlignY=58&descSize=18" alt="header" />

<a href="https://git.io/typing-svg">
  <img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=600&size=22&pause=1000&color=00F5D4&center=true&vCenter=true&width=640&lines=Hide+text+inside+BMP+images;Change+only+the+Least+Significant+Bit;Invisible+to+the+human+eye;Encode+%E2%86%92+Hide+%E2%86%92+Decode+%E2%86%92+Reveal" alt="Typing SVG" />
</a>

<br/>

![Language](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Format](https://img.shields.io/badge/Format-BMP-ff6b6b?style=for-the-badge)
![Interface](https://img.shields.io/badge/Interface-CLI-2ea44f?style=for-the-badge&logo=gnubash&logoColor=white)
![Status](https://img.shields.io/badge/Status-Working-00f5d4?style=for-the-badge)
![PRs](https://img.shields.io/badge/PRs-Welcome-brightgreen?style=for-the-badge)

</div>

---

## 📖 About

**Steganography** is the art of hiding the *existence* of a message, not just its meaning. This project implements **LSB (Least Significant Bit) steganography**: a secret text file is embedded inside a `.bmp` image by tweaking only the last bit of each pixel byte. The image looks identical to the eye, yet carries a hidden payload that can be extracted later.

> 🕵️ *Encryption hides what you say. Steganography hides that you said anything at all.*

---

## ✨ Features

| | Feature | Description |
|---|---|---|
| 🔐 | **Encode** | Embed a secret text file inside a BMP image |
| 🔓 | **Decode** | Recover the hidden message from a stego image |
| 📏 | **Capacity check** | Verifies the message fits in the image before encoding |
| 🪶 | **Minimal distortion** | Only the least significant bit of each byte changes |
| 🖥️ | **CLI based** | Simple command-line arguments, no GUI needed |

---

## 🧠 How It Works

Every pixel byte is a number from 0–255. Flipping its **last bit** changes the value by at most 1, which is imperceptible.

```mermaid
flowchart LR
    A[🖼️ Cover BMP] --> C{Capacity<br/>check}
    B[📄 secret.txt] --> C
    C -->|fits| D[⚙️ Embed bits into LSBs]
    C -->|too large| X[❌ Abort]
    D --> E[🖼️ stego.bmp]
    E --> F[🔍 Read LSBs]
    F --> G[📄 Recovered message]
```

### Bit-level example: hiding the letter `A` (`01000001`)

8 image bytes are needed to hide 1 character:

```text
Image byte (before)   Secret bit   Image byte (after)
11001010      ──────►    0     ──────►   11001010
10110111      ──────►    1     ──────►   10110111
11100100      ──────►    0     ──────►   11100100
00110010      ──────►    0     ──────►   00110010
10101101      ──────►    0     ──────►   10101100   ◄── LSB changed
01110110      ──────►    0     ──────►   01110110
11010011      ──────►    0     ──────►   11010010   ◄── LSB changed
10001100      ──────►    1     ──────►   10001101   ◄── LSB changed
```

> 📐 **Rule of thumb:** `1 character = 8 image bytes`, so the image must hold at least `message_size × 8` bytes of pixel data.

---

## 🚀 Getting Started

### Prerequisites

- GCC (or any C compiler)
- A **24-bit uncompressed `.bmp`** image

### Clone & Build

```bash
git clone https://github.com/Sahilhamids/lsb-image-steganography.git
cd lsb-image-steganography
gcc *.c -o stego
```

---

## 🎮 Usage

### 🔐 Encode (hide a message)

```bash
./stego -e <cover.bmp> <secret.txt> [output.bmp]
```

```bash
./stego -e beautiful.bmp secret.txt stego.bmp
```

### 🔓 Decode (reveal a message)

```bash
./stego -d <stego.bmp> [output_name]
```

```bash
./stego -d stego.bmp decoded.txt
```

### 🎬 Sample session

```text
$ ./stego -e beautiful.bmp secret.txt stego.bmp
✔ Arguments validated
✔ Image size: 1024 x 768
✔ Message size: 20 bytes
✔ Capacity check passed
✔ Encoding magic string ........ done
✔ Encoding file size ........... done
✔ Encoding secret data ......... done
🎉 Encoding successful → stego.bmp

$ ./stego -d stego.bmp decoded.txt
✔ Magic string verified
✔ Decoding secret data ......... done
🎉 Decoding successful → decoded.txt
```

### 🖼️ Before vs After

| Original (`beautiful.bmp`) | Stego (`stego.bmp`) |
|:---:|:---:|
| ![original](beautiful.bmp) | ![stego](stego.bmp) |

Can you spot the difference? Neither can your eyes, but `stego.bmp` carries the hidden message.

---

## 📂 Project Structure

```text
lsb-image-steganography/
├── 📄 main.c        # Entry point, CLI argument handling
├── 📄 encode.c/.h   # Capacity check, header copy, LSB encoding
├── 📄 decode.c/.h   # Magic string check, LSB decoding
├── 📄 types.h       # Shared enums and EncodeInfo struct
├── 🖼️ beautiful.bmp # Sample cover image
└── 📄 secret.txt    # Sample secret message
```

### 📦 Hidden data layout

```text
[ 54-byte BMP header ][ "#*" ][ ext size ][ ext ][ file size ][ secret data ... ]
        untouched       magic     4 B      ".txt"     8 B        1 char = 8 bytes
```

---

## 🛠️ Tech Stack

<div align="center">

![C](https://img.shields.io/badge/C-00599C?style=flat-square&logo=c&logoColor=white)
![Bitwise](https://img.shields.io/badge/Bitwise_Ops-ff9f1c?style=flat-square)
![File I/O](https://img.shields.io/badge/File_I%2FO-6c5ce7?style=flat-square)
![Linux](https://img.shields.io/badge/Linux-FCC624?style=flat-square&logo=linux&logoColor=black)

</div>

---

## 🔭 Future Improvements

- [ ] Support PNG and other lossless formats
- [ ] Hide any file type (images, PDFs, binaries)
- [ ] Password-protect the payload (XOR / AES)
- [ ] Use multiple LSBs for higher capacity
- [ ] Optional GUI

---

## ⚠️ Limitations

- Works only with **uncompressed BMP**; lossy formats like JPEG destroy LSB data.
- Capacity is limited by image size.
- Not encrypted by default, so anyone who knows the technique can extract the data.

---

## 🤝 Contributing

Contributions are welcome.

1. Fork the repo
2. Create a branch: `git checkout -b feature/awesome`
3. Commit: `git commit -m "Add awesome feature"`
4. Push and open a Pull Request

---

## 👨‍💻 Author

**Sahil Hamid Shaikh**

[![GitHub](https://img.shields.io/badge/GitHub-Sahilhamids-181717?style=for-the-badge&logo=github)](https://github.com/Sahilhamids)

<div align="center">

⭐ **If you found this useful, give it a star!** ⭐

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:2c5364,50:203a43,100:0f2027&height=120&section=footer" alt="footer" />

</div>
