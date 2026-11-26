#pragma once

#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace midikraft {

	class DataFile;

	// One decoded parameter of a patch, as shown in the parameter grid.
	struct PatchParameter {
		std::string id;    // Stable identifier, unique within one patch
		std::string name;  // Human readable label
		std::string group; // Section heading, may be empty
		int value = 0;     // Raw value as stored in the patch
		std::optional<int> minValue;
		std::optional<int> maxValue;
		std::string text;  // Display text; the value as a number when the synth gives none
		std::vector<std::string> options; // Optional display text for each value from minValue upwards, for choice parameters
		bool editable = true; // False for parameters that can only be shown
	};

	using PatchParameters = std::vector<PatchParameter>;
	using PatchParameterValues = std::vector<std::pair<std::string, int>>; // id and new raw value

	// Optional, decoded parameter list of a patch. An empty list means no parameters are available.
	class PatchParametersCapability {
	public:
		virtual ~PatchParametersCapability() = default;
		virtual PatchParameters getPatchParameters(DataFile const& patch) const = 0;

		// Optional editing. Returns a new data file with the values applied, leaving the given patch untouched,
		// or nullptr when the synth can't apply them.
		virtual bool canSetPatchParameters() const { return false; }
		virtual std::shared_ptr<DataFile> setPatchParameters(DataFile const& patch, PatchParameterValues const& values) const {
			(void)patch;
			(void)values;
			return nullptr;
		}
	};

}
