# Configuration file for the Sphinx documentation builder.
#
# This file only contains a selection of the most common options. For a full
# list see the documentation:
# https://www.sphinx-doc.org/en/master/usage/configuration.html

# -- Path setup --------------------------------------------------------------

# If extensions (or modules to document with autodoc) are in another directory,
# add these directories to sys.path here. If the directory is relative to the
# documentation root, use os.path.abspath to make it absolute, like shown here.
#
# import os
# import sys
# sys.path.insert(0, os.path.abspath('.'))

import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent / "_extensions"))

DOC_BASE = Path(__file__).resolve().parent


# Substitutions such as |ncs_version| are not expanded in external link URIs by
# Sphinx, so apply them when loading links.txt.
def _read_rst_substitutions(path: Path) -> dict[str, str]:
    substitutions: dict[str, str] = {}
    for line in path.read_text(encoding="utf-8").splitlines():
        match = re.match(r"\.\. \|([^|]+)\| replace:: (.*)", line)
        if match:
            substitutions[match.group(1)] = match.group(2)
    return substitutions


def _apply_substitutions(text: str, substitutions: dict[str, str]) -> str:
    for name, value in substitutions.items():
        text = text.replace(f"|{name}|", value)
    return text


_substitutions = _read_rst_substitutions(DOC_BASE / "shortcuts.txt")
NCS_VERSION_NUMBER = _substitutions.get("ncs_version", "latest")
_NCS_DOCS_BASE = f"https://nrfconnectdocs.nordicsemi.com/ncs/{NCS_VERSION_NUMBER}"
_NCS_DOCS_STORAGE = f"https://ncsdoc.z6.web.core.windows.net/ncs/{NCS_VERSION_NUMBER}"

# -- Project information -----------------------------------------------------

project = 'nRF Door Lock and Access Control Add-on'
copyright = '2026, Nordic Semiconductor'
author = 'Nordic Semiconductor'

# The full version, including alpha/beta/rc tags
release = ' '


# -- General configuration ---------------------------------------------------

# Add any Sphinx extension module names here, as strings. They can be
# extensions coming with Sphinx (named 'sphinx.ext.*') or your custom
# ones.
extensions = [
    'known_issues_filter',
    'memory_data',
    'memory_viz',
    'memory_layout_viz',
    'sphinx_tabs.tabs',
    'sphinx_copybutton',
    'sphinx_togglebutton',
    'sphinx.ext.autosummary',
    'sphinx.ext.intersphinx',
    'sphinx_substitution_extensions',
]

intersphinx_mapping = {
    "nrf": (f"{_NCS_DOCS_BASE}/nrf", f"{_NCS_DOCS_STORAGE}/nrf/objects.inv"),
    "zephyr": (f"{_NCS_DOCS_BASE}/zephyr", f"{_NCS_DOCS_STORAGE}/zephyr/objects.inv"),
    "matter": (f"{_NCS_DOCS_BASE}/matter", f"{_NCS_DOCS_STORAGE}/matter/objects.inv"),
    "mcuboot": (f"{_NCS_DOCS_BASE}/mcuboot", f"{_NCS_DOCS_STORAGE}/mcuboot/objects.inv"),
}

# Add any paths that contain templates here, relative to this directory.
templates_path = ['_templates']

# List of patterns, relative to source directory, that match files and
# directories to ignore when looking for source files.
# This pattern also affects html_static_path and html_extra_path.
exclude_patterns = ['.venv']


# -- Options for HTML output -------------------------------------------------

# The theme to use for HTML and HTML Help pages.  See the documentation for
# a list of builtin themes.
#
html_theme = 'sphinx_ncs_theme'

html_theme_options = {
    'docsets': {},
    "ncs_url": f"{_NCS_DOCS_BASE}/nrf/",
    "ncs_label": "nRF Connect SDK Docs",
    "addons_url": "https://nrfconnect.github.io/ncs-app-index/",
    "bare_metal_url": "",
    "logo_url": "https://docs.nordicsemi.com",
}

html_show_sphinx = False
html_extra_path = ['versions.json']

# Add any paths that contain custom static files (such as style sheets) here,
# relative to this directory. They are copied after the builtin static files,
# so a file named "default.css" will overwrite the builtin "default.css".
# html_static_path = ['_static'] (currently not in use)

# Shortcuts go to the prolog, so that substitutions are already defined when
# directives such as code-block with :substitutions: are processed.
# Links go to the epilog.
rst_prolog = (DOC_BASE / "shortcuts.txt").read_text(encoding="utf-8") + "\n"
rst_epilog = _apply_substitutions(
    (DOC_BASE / "links.txt").read_text(encoding="utf-8"), _substitutions
)

# -- Options for sphinx_ncs_theme -------------------------------------------
html_theme_options = {
    "docset": "aliro",
    "docsets": {},
}
