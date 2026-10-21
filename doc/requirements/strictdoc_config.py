"""Standalone StrictDoc configuration; independent of the PPL build system."""

from strictdoc.core.project_config import ProjectConfig


def create_config() -> ProjectConfig:
    return ProjectConfig(
        project_title="Parma Polyhedra Library requirements",
        grammars={"@ppl": "schema/ppl.sgra"},
    )
