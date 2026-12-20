"""One catalogue field per example. Backslashes are escaped before newlines."""

import re


def encode_example(code):
    return code.replace("\\", "\\\\").replace("\n", r"\n").replace("|", r"\p")


def decode_example(field):
    escapes = {"n": "\n", "\\": "\\", "p": "|"}
    return re.sub(r"\\([\\np])", lambda m: escapes[m[1]], field)
