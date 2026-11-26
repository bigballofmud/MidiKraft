#pragma once

#include <optional>
#include <string>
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
	};

	using PatchParameters = std::vector<PatchParameter>;

	// Optional, decoded parameter list of a patch. An empty list means no parameters are available.
	class PatchParametersCapability {
	public:
		virtual ~PatchParametersCapability() = default;
		virtual PatchParameters getPatchParameters(DataFile const& patch) const = 0;
	};

}
