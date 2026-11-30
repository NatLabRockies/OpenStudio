# Security

## Measures are programs

An OpenStudio measure is a Ruby or Python program. When OpenStudio runs a
measure, that program has the same access as you do: it can read and change
your files, start other programs and use the network. OpenStudio does not
restrict what a measure does.

A model shared as a folder can carry measures with it, in `measures/` next to
the `.osm` or in the directories an `.osw` workflow names. Running that model's
workflow runs those measures. The same applies to measures downloaded from the
[Building Component Library](https://bcl.nrel.gov/), a gem, or any other
source: BCL measures are not security-reviewed.

Loading an `.osm` file reads data and runs no measure. The code runs when you
apply a measure or run a workflow.

## Running measures you did not write

Pick the first option that fits how you work.

1. **Read the measure.** Open `measure.rb` or `measure.py` and everything under
   `resources/`. Look for network calls, shell commands (`system`, backticks,
   `subprocess`) and file access outside the run directory. This is enough for
   a short measure from a source you know.

2. **Run it in Docker with no network.** The
   [`nrel/openstudio`](https://hub.docker.com/r/nrel/openstudio) image holds the
   OpenStudio CLI. Copy the model and its measures into a folder that holds
   nothing else, then mount only that folder:

   ```bash
   docker run --rm --network none \
     -v "$PWD":/work -w /work \
     nrel/openstudio:3.11.0 \
     openstudio run -w workflow.osw
   ```

   The measure can read and change everything in the mounted folder and nothing
   else on your machine, and it cannot reach the network. A measure that needs
   the network (for example to download a weather file) fails; drop
   `--network none` only for a measure you have read.

3. **Use openstudio-mcp.** If you work through an AI assistant,
   [openstudio-mcp](https://github.com/NatLabRockies/openstudio-mcp) runs
   OpenStudio in a Docker container and adds a second sandbox around each
   measure: an unprivileged user, a filesystem limited to the run directory, and
   no outbound network by default. See its
   [Security and simulation sandbox](https://github.com/NatLabRockies/openstudio-mcp#security-and-simulation-sandbox)
   section. The full sandbox needs the Docker image; it is not available when
   the server runs directly on macOS or Windows.

4. **Use a virtual machine** when you need the OpenStudio Application or
   another desktop tool and cannot use the options above. Keep nothing in the
   VM that you would not hand to the measure's author.

None of these makes a hostile measure's *results* trustworthy. They only limit
what it can do to your machine.
