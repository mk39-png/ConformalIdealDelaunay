// Some copyright notice here at the top left

#include <igl/readOBJ.h>
#include <igl/read_triangle_mesh.h>
#include <igl/writeOBJ.h>
#include <CLI/CLI.hpp>
#include "ConformalInterface.hh"
#include "mpreal.h"
#include "mpfr.h"
#include "math.h"


struct RenderInfo {

};



inline void read_angles(
	const std::string& filename,
	Eigen::VectorXd& Th_hat
) {
	// Utilizing temporary vector to accumulate value for Eigen VectorXd storage
	std::vector<double> temp_Th_hat;

	// Open file
	std::ifstream input_file(filename);
	
	// Leave if file does not exist.
	if (!input_file) { 
		return;
	}

	// Read file line-by-line
	std::string line;
	int row = 0;

	// TODO: double check that this works.
	while (std::getline(input_file, line))
	{
		std::istringstream iss(line);
		std::string angle;
		std::getline(iss, angle, '\n');
		temp_Th_hat.push_back(std::stod(angle));
		++row;
	}

	// Stores Vector values into Eigen equivalent
	Th_hat = Eigen::Map<Eigen::VectorXd>(temp_Th_hat.data(), temp_Th_hat.size());

	// Close file
	input_file.close();
}


void do_conformal(std::string filename, std::string input, std::string output, 
	std::string output_type = "param", std::string output_format = "obj", 
	bool use_mpf = false, bool error_log = false, bool energy_cond = false, bool energy_samples  = false, 
	std::string suffix = "", bool flip_count = false, int precision = 0, // TODO: check if precision is correct value
	bool no_round_Th_hat = false, bool print_summary = false, int eps = 0, 
	bool no_plot_result = false, bool bypass_overlay = false, int max_itr = 5, 
	bool no_lm_reset = false, bool do_reduction = false, 
	int lambda0 = 1, int bound_norm_thres = 1, int log_level = 2) {


	// TODO: work with mpreal types rather than default C++ types, at least when MPFR macro is deactivate
	if (use_mpf) {
		mpfr::mpreal::set_default_prec(precision);
	}
	else {
		mpfr::mpreal::set_default_prec(100);
	}


	// TODO: use macro for use_mpf or whatnot... there appears to be two options
	// Either macro or some dispatcher for double vs mpreal::float

	  // Get input mesh
	Eigen::MatrixXd V, uv, N;
	Eigen::MatrixXi F, FT, FN;
	igl::read_triangle_mesh(filename, V, F);

	// File file format dot separator and append suffix to filename
	size_t dot_index = filename.find(".");
	std::string name = filename.substr(0, dot_index);
	name.append(suffix);

	// Now, load all of the vertex angles Th_hat from file
	// Which was where that whole issue came into play.
	std::vector<double> Th_hat;

	// Round rational multiple of pi to multiprecision accuracy
	if (use_mpf && !no_round_Th_hat) {
		for (size_t i = 0; i < Th_hat.size(); ++i) {
			double angle = Th_hat.at(i);

			// TODO: sort out different types depending on user input
			// int n = round(60.0 * angle / mpfr::const_pi());
		}
	}

	// Identify the cones - used for visualization
	std::vector<bool> is_boundary = igl::is_border_vertex(F);

	// Need to build double mesh when it has boundary
	// TODO: sum up build double
	// As in, check to see if any of is_boundary contains "false"
	bool build_double = false;
}





int main(int argc, char* argv[]) {
	// Get command line arguments 
	CLI::App app{ "Run the conformal map with options." };

	// List of arguments are below
	std::string input_dir = "./";
	std::string output = "out";
	std::string filename = "./";

	// TODO: some of the boolean flags below may be true by default... will have to double check
	bool use_mpf = false;
	bool do_reduction = false;
	int precision;
	int max_itr = 50;
	bool energy_cond = false;
	bool energy_samples = false;
	bool error_log = false;
	bool flip_count = false;
	bool no_round_Th_hat = false;
	bool print_summary = false;
	bool no_plot_result = false;
	bool bypass_overlay = false;
	bool no_lm_reset = false;
	std::string suffix = "";
	int eps = 0; // TODO: what is the eps default anyways?
	double lambda0 = 1.0;
	double bound_norm_thres = 1e-10;
	std::string output_type = "render";
	std::string output_format = "png";
	int log_level = 2;
	spdlog::level::level_enum log_levl = spdlog::level::off;

	app.add_option("-i,--input", input_dir, "Input folder that stores obj files and Th_hat") 
		->check(CLI::ExistingDirectory)
		->required();
	app.add_option("-o, --output", output, "Output folder for stats");
	app.add_option("-f, --fname", filename, "Filename of the obj file");
	app.add_flag("--use_mpf", use_mpf, "True for enabling multiprecision");
	app.add_flag("--do_reduction", do_reduction, "Do reduction for search direction");
	app.add_option("-p,--prec", precision, "Choose the mantissa value of multiprecision floats (MPF)");
	app.add_option("-m,--max_itr", max_itr, "Choose the maximum number of iterations");
	app.add_flag("--energy_cond", energy_cond, "True for enabling energy computation for line-search");
	app.add_flag("--energy_samples", energy_samples, "True for writing out energy sample and Newton decrement before line-search");
	app.add_flag("--error_log", error_log, "True for enabling writing out the max/avg angle errors per Newton iteration");
	app.add_flag("--flip_count", flip_count, "True for enabling collecting flip type stats");
	app.add_flag("--no_round_Th_hat", no_round_Th_hat, "True for NOT rounding Th_hat values to multiples of pi/60");
	app.add_flag("--print_summary", print_summary, "Print a summary table contianing target angle range and final max curvature error");
	app.add_flag("--no_plot_result", no_plot_result, "True for NOT rendering the results. Used only for reproducing figures to speedup");
	app.add_flag("--bypass_overlay", bypass_overlay, "True for NOT computing overlay. Used only for reproducing figures to speedup");
	app.add_flag("--no_lm_reset", no_lm_reset, "True for using double the previous lambda for line-search");
	app.add_option("--suffix", suffix, "ID assigned to each model for the random test");
	app.add_option("--eps", eps, "Target error threshold");
	app.add_option("--lambda0", lambda0, "Initial lambda value, default = 1");
	app.add_option("--bound_norm_thres", bound_norm_thres, "Threshold to drop the norm bound");
	app.add_option("--output_type", output_type, "Output type selection: 'render', 'he_metric', 'vf_metric', 'param'");
	// TODO: replace pickle with something like "binary" or whatever the Eigen equivalent is...
	app.add_option("--output_format", output_format, "Output file format selection: 'png', 'pickle', 'obj'");
	app.add_option("--log_level", log_level, "Console logger info level [verbose 0-6]");

	CLI11_PARSE(app, argc, argv);

	// Do the main logic here.
	do_conformal(filename, input_dir, output, output_type, output_format, use_mpf, error_log, energy_cond, energy_samples, suffix, flip_count, precision,
		no_round_Th_hat, print_summary, eps, no_plot_result, bypass_overlay, max_itr, no_lm_reset, do_reduction, lambda0, bound_norm_thres, log_level);
}