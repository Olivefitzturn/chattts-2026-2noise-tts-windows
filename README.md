<p align="center"><img src="screenshots/logo.png" alt="ChatTTS 2026 logo" width="96"></p>
<h1 align="center">ChatTTS 2026</h1>
<p align="center">Generative dialogue TTS from 2noise: local Chinese and English speech with laughter, pauses and speaker control, a Gradio WebUI and a command line</p>
<p align="center"><b>ChatTTS 2026 0.2.5 — free download for Windows 10 and Windows 11 (full version, offline installer, x64)</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-AGPL--3.0-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-0.2.5-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cv/download_chattts-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

ChatTTS is an open-source text-to-speech model from the 2noise team, built for dialogue scenarios such as voice assistants and LLM chat. The repository at github.com/2noise/ChatTTS was created on 27 May 2024 and on 31 December 2026 it showed 40,228 stars and 4,254 forks, last pushed on 10 April 2026 and not archived. The latest tagged release is v0.2.5, published on 10 April 2026, and the same version is on PyPI as ChatTTS. Code ships under AGPL-3.0, while the published model weights carry a CC BY-NC 4.0 license for research and non-commercial use.

The main model was trained on more than 100,000 hours of Chinese and English audio; the open weights on Hugging Face are the 40,000-hour pre-trained base model without supervised fine-tuning. It is a generative autoregressive system with a DVAE audio tokenizer and a Vocos vocoder, running at 24 kHz. The design focuses on prosody: the model predicts and can be steered through tokens such as [laugh], [uv_break] and [lbreak], and a refine-text pass accepts prompts like [oral_2][laugh_0][break_4] to shift interjections, pauses and speaking style.

Two interfaces ship with the repository. examples/web/webui.py starts a Gradio WebUI with Input Text, Sample Text, a Sample Audio or Sample Audio Code tab, timbre presets, audio and text seeds, a Speaker Embedding field, temperature, top_P and top_K sliders, streaming and split-batch switches, and an Output Audio player. examples/cmd/run.py runs the same model from the command line and saves MP3 files. Python code calls ChatTTS.Chat directly with InferCodeParams and RefineTextParams. This page is an independent reference for the Windows install; the button above leads to our own download page.

## Screenshots

![ChatTTS WebUI default view with the Input Text box holding the Chinese example, Sample Audio and Sample Audio Code tabs, Refine text checkbox, Audio Temperature, top_P and top_K sliders, Timbre dropdown set to Default, Audio Seed, Text Seed, Speaker Embedding, DVAE Coefficient, Generate button and Output Audio panel](screenshots/chattts-2026-1.jpg)

![ChatTTS WebUI after selecting the English example What is your favorite english food?, showing the Sample Text box with Drop Audio Here upload area, Timbre set to Default, Audio Seed 245, Text Seed 531, Split Batch 4 and the Examples table at the bottom](screenshots/chattts-2026-2.jpg)

<p align="center">
  <a href="https://software-expert.cv/download_chattts-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features

- **Dialogue-oriented speech model:** ChatTTS is tuned for conversational speech such as assistant replies, with multi-speaker support and natural turn rhythm. The main model was trained on more than 100,000 hours of Chinese and English audio; the open weights are the 40,000-hour pre-trained base model, and both languages are listed as supported without any language tag.
- **Prosody tokens inside the text:** Laughter, pauses and interjections are explicit tokens. In word-level control mode the input can contain [uv_break], [laugh] and [lbreak], for example What is [uv_break]your favorite english food?[laugh][lbreak]. In sentence-level control the refine prompt takes [oral_0-9], [laugh_0-2] and [break_0-7], such as [oral_2][laugh_0][break_6], before synthesis.
- **Speaker sampling and voice cloning:** chat.sample_random_speaker() draws a speaker embedding from a Gaussian and returns a string that can be stored for a repeatable timbre. ChatTTS.Chat.InferCodeParams accepts that string as spk_emb. The WebUI wraps this as a Timbre dropdown with Default and Timbre1 to Timbre9 presets, an Audio Seed field and a Speaker Embedding box. A sample audio clip can also be uploaded or pasted as a sample code so the speaker embedding is derived from it, and the DVAE encoder is open source for zero-shot cloning.
- **Refine-text pass and seeds:** With Refine text enabled, the model rewrites the input into a refined spoken form with interjections and pauses, shown in the Output Text box before synthesis. Text Seed, Audio Seed, Audio Temperature, top_P and top_K govern that pass and the speech decode; defaults in the WebUI examples are temperature 0.3, top_P 0.7 and top_K 20 for the Chinese example. The refine prompt also accepts temperature, top_P, top_K and manual_seed.
- **Gradio WebUI in examples/web:** python examples/web/webui.py starts the interface shown in the screenshots on port 8080. It has Input Text and Sample Text boxes, Sample Audio and Sample Audio Code tabs, the Refine text checkbox, Audio Temperature, top_P and top_K sliders, Timbre, Audio Seed, Text Seed, Speaker Embedding, DVAE Coefficient with a Reload button, Auto Play, Stream Mode, Split Batch, Generate and Interrupt buttons, Output Text, Output Audio and a table of built-in examples.
- **Streaming and split batch:** Stream Mode in the WebUI streams audio chunks as they are produced, and split_batch divides long text into batches before synthesis. In Python, chat.infer accepts stream=True and returns a generator over audio chunks; split_text and max_split_batch control batching. The README roadmap lists streaming audio generation as done.
- **Command line runner:** python examples/cmd/run.py takes one or more text arguments and saves each result to output_audio_n.mp3 in the current folder. The script uses the same ChatTTS.Chat API as the WebUI, so scripts and batch jobs do not need the browser interface.
- **Python API with InferCodeParams and RefineTextParams:** The basic path is chat = ChatTTS.Chat(); chat.load(compile=False); wavs = chat.infer(texts); then torchaudio.save with a 24000 sample rate. Advanced control passes ChatTTS.Chat.InferCodeParams with spk_emb, temperature, top_P and top_K, and ChatTTS.Chat.RefineTextParams with a prompt, plus skip_refine_text=True for word-level token control.
- **Optional acceleration paths:** chat.load(compile=True) enables torch compile for better performance. The README lists vLLM 0.2.7 as an optional Linux-only path with safetensors and torchaudio, while TransformerEngine and FlashAttention-2 are marked as not recommended because the first is unfinished and the second slowed generation down in testing.
- **What changed in 0.2.5:** The release published on 10 April 2026 adds partial DirectML support, fixes RuntimeError: narrow(): length must be non-negative in issue 955, adds missing dependencies to requirements.txt, and keeps tracking with the latest transformers releases.
- **License and usage notes:** The code is AGPL-3.0 and the model is CC BY-NC 4.0 for educational and research use. The authors state that a small amount of high-frequency noise was added during training and audio quality was compressed toward MP3 to limit misuse, and they ask that the project is used responsibly. The repository notes English is still experimental compared with Chinese.

## What's new in 0.2.5

- **Dialogue-oriented speech model**
- **Prosody tokens inside the text**
- **Speaker sampling and voice cloning**
- **Refine-text pass and seeds**

## How to install

1. Install Python 3.11, for example conda create -n chattts python=3.11 followed by conda activate chattts, or create a venv with py -3.11 -m venv chattts-env and activate it in PowerShell.
2. Clone the repository with git clone https://github.com/2noise/ChatTTS, enter the folder, and run pip install --upgrade -r requirements.txt. Install the torch and torchaudio wheels that match your CUDA version.
3. Start the WebUI with python examples/web/webui.py and open http://127.0.0.1:8080. The script loads the model, fills the Speaker Embedding for the selected Audio Seed and shows the DVAE coefficient.
4. Type text into Input Text, or click a row in the Examples table to load a preset such as What is your favorite english food?.
5. Leave Refine text on if you want the model to insert laughter and pauses automatically, or switch it off and place tokens like [uv_break], [laugh] and [lbreak] in the text yourself.
6. Choose a Timbre preset or set Audio Seed, then adjust Audio Temperature, top_P and top_K. Defaults for the first example are 0.3, 0.7 and 20. Press Generate and the refined text appears in Output Text while Output Audio fills in.
7. For a cloned voice, open the Sample Audio tab, upload a short clip, then copy the generated code from the Sample Audio Code tab, paste it into Sample Audio Code and enter the matching Sample Text.
8. For batch work without the browser, run python examples/cmd/run.py "Your text 1." "Your text 2." and collect output_audio_n.mp3 files from the working folder.
9. In Python, load the model once with chat = ChatTTS.Chat(); chat.load(compile=False), then call chat.infer with params_refine_text and params_infer_code for control, and save with torchaudio.save at 24000 Hz.
10. Enable Stream Mode in the WebUI or pass stream=True to chat.infer to receive audio chunk by chunk, and raise Split Batch for long passages.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 or Windows 11, 64-bit. There is no MSI or EXE installer: the project runs from Python in PowerShell. Linux and macOS use the same commands, with the optional vLLM and TransformerEngine paths restricted to Linux | Windows 11 x64 with an NVIDIA GPU |
| Python | The README suggests a conda environment with Python 3.11. The package needs torch 2.1.0 or newer and transformers 4.41.1 or newer, and release 0.2.5 added missed dependencies to requirements.txt | Python 3.11 in a dedicated conda or venv environment |
| GPU and VRAM | At least 4 GB of GPU memory is needed for a 30-second clip. The README quotes about 7 semantic tokens per second and a real-time factor around 0.3 on an RTX 4090. Release 0.2.5 added partial DirectML support on Windows GPU stacks; CPU inference works but is slow | NVIDIA RTX 4090 class card with 4 GB or more free |
| PyTorch and CUDA | torch>=2.1.0 and torchaudio come from PyPI; install the wheel that matches the local CUDA version. chat.load(compile=True) needs a compiler toolchain, while compile=False is the default in the README example | Latest stable PyTorch wheel built for your CUDA version |
| Disk Space | The weights are downloaded from Hugging Face on first load and cached locally. The Python environment with torch and torchaudio is several gigabytes on its own | 10 GB free plus room for cached models and output audio |
| Internet | Needed on first run to pull the 2Noise/ChatTTS weights, or point chat.load at a local model folder. After the cache is filled, synthesis works offline | A fast link or a mirror for the initial weight download |
| Audio tools | MP3 output in the WebUI is used when ffmpeg is on PATH; without ffmpeg the page falls back to WAV output. pydub and av are in requirements.txt for audio handling | ffmpeg on PATH for MP3 output |

## Compatibility

- Windows 10 and Windows 11 x64 through Python and pip in PowerShell, no native installer exists
- Linux and macOS use the same commands; vLLM and TransformerEngine options are Linux only
- Python 3.11 recommended by the conda instructions; torch>=2.1.0, torchaudio, transformers>=4.41.1, vocos and vector_quantize_pytorch from requirements.txt
- GPU with at least 4 GB VRAM for a 30-second clip; partial DirectML support added in 0.2.5; CPU inference works without a GPU
- Output format: 24 kHz audio, MP3 in the WebUI and CLI when ffmpeg is present, WAV fallback without it
- Languages: Chinese and English; English is marked experimental in the README example
- WebUI: Gradio, python examples/web/webui.py, default port 8080, flags --server_name, --server_port, --custom_path, --coef, --disable_cache, --experimental
- CLI: python examples/cmd/run.py with one or more texts, writes output_audio_n.mp3
- License: code AGPL-3.0, model CC BY-NC 4.0 (research and non-commercial use)
- Source: github.com/2noise/ChatTTS, 40,228 stars, 4,254 forks, created 27 May 2024, last push 10 April 2026, not archived
- Latest release v0.2.5 published 10 April 2026; PyPI package ChatTTS 0.2.5

## FAQ

<details>
<summary>Is ChatTTS free to use?</summary>

The code is released under AGPL-3.0. The model weights on Hugging Face are published under CC BY-NC 4.0, which the README describes as intended for educational and research use and not for commercial or illegal purposes. Treat commercial deployment as requiring separate permission from the authors.

</details>

<details>
<summary>Which Windows file do I download?</summary>

There is no Windows installer. The project is a Python package: install Python 3.11, create an environment, run pip install --upgrade -r requirements.txt from the cloned repository, then start the interface with python examples/web/webui.py or the command line example examples/cmd/run.py.

</details>

<details>
<summary>How much VRAM do I need?</summary>

The README quotes at least 4 GB of GPU memory for a 30-second audio clip, and a real-time factor around 0.3 on an RTX 4090 at roughly 7 semantic tokens per second. DirectML support added in 0.2.5 is partial, and CPU inference works but is much slower.

</details>

<details>
<summary>Does it work on Windows without an NVIDIA GPU?</summary>

The package runs on any PyTorch backend. Release 0.2.5 added partial DirectML support for Windows GPU stacks, and chat.load accepts device selection through PyTorch. On CPU it runs, but expect far slower than real time for longer clips.

</details>

<details>
<summary>What can I control in the generated speech?</summary>

In the current release the token-level controls are [laugh], [uv_break] and [lbreak] for word-level input, plus the refine prompt tokens oral_0 to oral_9, laugh_0 to laugh_2 and break_0 to break_7 for sentence-level control. Emotional control beyond laughter and pauses is on the roadmap but not in the open weights.

</details>

<details>
<summary>Why does the output vary between runs?</summary>

The model is autoregressive and samples with temperature, top_P and top_K, and the audio and text seeds decide the starting point. The README notes the instability with multi-speaker or weaker audio quality and suggests running several samples to find a good result. Fixing Audio Seed and Text Seed makes a run repeatable, and a sampled Speaker Embedding can be stored to reuse the same timbre.

</details>

<details>
<summary>How does voice cloning work?</summary>

The WebUI can derive a speaker embedding from a short uploaded clip through the Sample Audio tab, and the DVAE encoder for zero-shot cloning is open source. In Python, chat.sample_audio_speaker produces the embedding string that InferCodeParams accepts, or use chat.sample_random_speaker for a random voice.

</details>

<details>
<summary>Why is MP3 used for output?</summary>

When ffmpeg is available the WebUI writes MP3, otherwise it falls back to WAV. The authors also say the released model was trained with a small amount of high-frequency noise and MP3-style compression on purpose to limit misuse.

</details>

<details>
<summary>Should I install vLLM, TransformerEngine or FlashAttention-2?</summary>

vLLM 0.2.7 is optional and Linux only. The README marks TransformerEngine as not recommended because adaptation is unfinished and FlashAttention-2 as not recommended because it slowed generation in the linked issue. For normal use the plain PyTorch path with torch.compile via chat.load(compile=True) is the documented route.

</details>

<details>
<summary>Does streaming work in the WebUI?</summary>

Yes. Stream Mode sends chunks as they are produced, and in Python chat.infer with stream=True yields chunks from a generator. Split Batch controls how long text is divided before synthesis.

</details>

<details>
<summary>What changed in 0.2.5?</summary>

Published on 10 April 2026: partial DirectML support, a fix for RuntimeError: narrow(): length must be non-negative in issue 955, missing dependencies added to requirements.txt, and compatibility tracking with the latest transformers releases. The previous release 0.2.4 was published in May 2025.

</details>

<details>
<summary>Where do the screenshots come from?</summary>

Both are captures of the official Gradio page from examples/web/webui.py, rendered locally with the repository's own script on 31 December 2026. The first shows the default state with the Chinese example in Input Text, the Timbre dropdown, seeds, Speaker Embedding and DVAE Coefficient. The second shows the same page after selecting the English example What is your favorite english food?, with the Examples table visible at the bottom.

</details>

<details>
<summary>Where can I download ChatTTS 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the ChatTTS 2026 0.2.5 offline installer guide for Windows 10 and Windows 11 (x64) with system requirements, screenshots and FAQ. Keywords: chattts 2026 free download, chattts 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cv/download_chattts-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the AGPL-3.0 License. Copyright (c) 2026 2noise.
