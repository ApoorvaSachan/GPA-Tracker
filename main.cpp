#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <iostream>
#include <vector>

using namespace std;

struct Course {
	char name[64] = ""; // Fixed-size char array for text input fields
	int credits = 4;    // Default to a standard 4-credit course
	int grade_points = 10; // Default to an 'O' or 10 grade point allocation
};

int main() {
	//1. Initialize GLFW
	if (!glfwInit()) {
		cerr << "Failed to initialize GLFW" << endl;
		// Handle initialization failure (e.g., exit the program)
		// cerr is used for standard error output, and we can return a non-zero value to indicate an error
		return -1;
	}
	// 2. Setting the OpenGL Rules (Version 3.3 Core)
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// 3. Create the actual OS window frame
	GLFWwindow* window = glfwCreateWindow(1280, 720, "GPA Tracker Dashboard", nullptr, nullptr);
	if (!window) {
		cerr << "Failed to create GLFW window!" << endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);

	// 4. Initialize Dear ImGui Core and Backends
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGui::StyleColorsDark();

	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330");

	// 5. The Active Application Loop
	while (!glfwWindowShouldClose(window)) {
		// A. Poll OS events
		glfwPollEvents();

		// B. Start a brand new ImGui Frame
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		// --- YOUR PLAYGROUND START ---
		// C. Your GUI Layout Code
		ImGui::Begin("GPA Tracker Core");

        // 1. Persistent State Data Arrays and Fields
        static vector<Course> courses;
        static float previous_cgpa = 0.0f;
        static int previous_credits = 0;

        // --- SECTION A: HISTORICAL DATA ACQUISITION ---
        ImGui::Text("Historical Academic Profile");
        ImGui::Separator();

        // Input fields for your past academic benchmarks (e.g., Sem 1 performance)
        ImGui::InputFloat("Previous CGPA / SGPA", &previous_cgpa, 0.01f, 0.1f, "%.2f");
        ImGui::InputInt("Total Previous Credits", &previous_credits);

        // Clamp bounds manually to ensure safe mathematical boundaries
        if (previous_cgpa < 0.0f)  previous_cgpa = 0.0f;
        if (previous_cgpa > 10.0f) previous_cgpa = 10.0f;
        if (previous_credits < 0)  previous_credits = 0;

        ImGui::Spacing();
        ImGui::Spacing();

        // --- SECTION B: CURRENT SEMESTER MANAGER ---
        ImGui::Text("Current Semester Course Manager");
        ImGui::Separator();

        if (ImGui::Button("Add Course Row")) {
            courses.push_back(Course());
        }
        ImGui::SameLine();
        if (ImGui::Button("Clear All") && !courses.empty()) {
            courses.clear();
        }

        ImGui::Separator();

        // Variables for Current Semester Math Pipeline
        int current_semester_credits = 0;
        int current_weighted_points = 0;
        float calculated_sgpa = 0.0f;

        // Generate dynamic rows and calculate on the fly
        for (size_t i = 0; i < courses.size(); i++) {
            ImGui::PushID(i);

            ImGui::InputText("Course Name", courses[i].name, sizeof(courses[i].name));
            ImGui::SliderInt("Credits", &courses[i].credits, 0, 5);
            ImGui::SliderInt("Grade Points", &courses[i].grade_points, 0, 10);

            current_semester_credits += courses[i].credits;
            current_weighted_points += (courses[i].credits * courses[i].grade_points);

            if (ImGui::Button("Remove")) {
                courses.erase(courses.begin() + i);
            }

            ImGui::Separator();
            ImGui::PopID();
        }

        // Calculate current semester performance metrics
        if (current_semester_credits > 0) {
            calculated_sgpa = (float)current_weighted_points / (float)current_semester_credits;
        }

        // --- SECTION C: CUMULATIVE CORE MATHEMATICS ---
        int overall_total_credits = previous_credits + current_semester_credits;
        float calculated_cgpa = 0.0f;

        if (overall_total_credits > 0) {
            // Formula: Total lifetime points divided by total lifetime credits
            double total_lifetime_points = ((double)previous_cgpa * previous_credits) + current_weighted_points;
            calculated_cgpa = (float)(total_lifetime_points / overall_total_credits);
        }

        // --- SECTION D: DASHBOARD METRICS DISPLAY ---
        ImGui::Spacing();
        ImGui::Text("Live Metrics Summary:");
        ImGui::BulletText("Current Sem Registered Credits: %d", current_semester_credits);
        ImGui::BulletText("Combined Lifetime Credits: %d", overall_total_credits);

        // Color-coded status readouts
        if (calculated_sgpa >= 8.0f) {
            ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Current Semester SGPA: %.2f", calculated_sgpa);
        }
        else {
            ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "Current Semester SGPA: %.2f", calculated_sgpa);
        }

        ImGui::TextColored(ImVec4(0.0f, 0.7f, 1.0f, 1.0f), "Updated Cumulative CGPA: %.2f", calculated_cgpa);

        ImGui::Separator();
        ImGui::Spacing();

        // --- SECTION E: DATA PERSISTENCE TRiggers ---
        // The submit action button to finalize, record, and log execution snapshots
        if (ImGui::Button("Submit and Record Data Layout", ImVec2(-1, 40))) {
            cout << "\n=== ACADEMIC RECORD SNAPSHOT REGISTERED ===" << endl;
            cout << "Previous Baseline: " << previous_credits << " Credits @ " << previous_cgpa << " CGPA" << endl;
            cout << "Current Semester: " << current_semester_credits << " Credits @ " << calculated_sgpa << " SGPA" << endl;
            cout << "New Calculated Lifetime CGPA: " << calculated_cgpa << endl;
            cout << "===========================================\n" << endl;
        }

		ImGui::End();
		// --- YOUR PLAYGROUND END ---

		// D. Rendering and Clearing the screen
		ImGui::Render();
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		// E. Push drawn data onto the screen
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
		glfwSwapBuffers(window);
	}
	// 6. Cleanup Resources
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();

	glfwDestroyWindow(window);
	glfwTerminate();

    return 0;
}