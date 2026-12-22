"""ASCII and the 2,350 precomposed KS X 1001 syllables supported by the renderer."""


def encode(text):
    data = text.encode("euc_kr")
    # Python also accepts symbols and eight-byte decomposed Hangul sequences.
    for char in text:
        if not char.isascii():
            code = char.encode("euc_kr")
            if len(code) != 2 or not 0xb0 <= code[0] <= 0xc8:
                raise ValueError(f"Unsupported Korean font character: {char!r}")
    return data
