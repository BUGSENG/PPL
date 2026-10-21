"""StrictDoc configuration for standalone and Autotools exports."""

from strictdoc.core.project_config import ProjectConfig


def create_config() -> ProjectConfig:
    return ProjectConfig(
        project_title="Parma Polyhedra Library requirements",
        grammars={"@ppl": "schema/ppl.sgra"},
    )
