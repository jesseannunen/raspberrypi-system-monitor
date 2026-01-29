#include <gtk/gtk.h>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <thread>
#include <chrono>
#include <locale.h>

// ---------- Helper functions ----------

std::string get_cpu_temp() {
    std::ifstream file("/sys/class/thermal/thermal_zone0/temp");
    int temp_milli = 0;
    file >> temp_milli;

    double temp = temp_milli / 1000.0;

    std::ostringstream ss;
    ss << u8"CPU lämpötila: "
       << std::fixed << std::setprecision(1)
       << temp << u8" °C";

    return ss.str();
}

std::string get_ram_usage() {
    std::ifstream file("/proc/meminfo");
    std::string key;
    long total = 0, free = 0;

    while (file >> key) {
        if (key == "MemTotal:") file >> total;
        else if (key == "MemAvailable:") {
            file >> free;
            break;
        } else {
            file.ignore(256, '\n');
        }
    }

    long used = total - free;

    std::ostringstream ss;
    ss << "RAM: " << used / 1024 << " / " << total / 1024 << " MB";
    return ss.str();
}

std::string get_fan_status() {
    std::ifstream file("/sys/class/thermal/cooling_device0/cur_state");
    int state = 0;

    if (file.good()) {
        file >> state;
        return state > 0 ? "Tuuletin: ON" : "Tuuletin: OFF";
    }

    return "Tuuletin: N/A";
}

// ---------- GTK callback ----------

gboolean update_labels(gpointer data) {
    GtkWidget **labels = (GtkWidget **)data;

    gtk_label_set_text(GTK_LABEL(labels[0]), get_cpu_temp().c_str());
    gtk_label_set_text(GTK_LABEL(labels[1]), get_ram_usage().c_str());
    gtk_label_set_text(GTK_LABEL(labels[2]), get_fan_status().c_str());

    return TRUE; // jatka timeria
}

// ---------- MAIN ----------

int main(int argc, char *argv[]) {
    setlocale(LC_ALL, "");

    bool nogui = false;
    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "--nogui") {
            nogui = true;
        }
    }

    // ===== GUI MODE =====
    if (!nogui) {
        gtk_init(&argc, &argv);

        GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
        gtk_window_set_title(GTK_WINDOW(window), "Raspberry Pi Monitor");
        gtk_window_set_default_size(GTK_WINDOW(window), 280, 150);
        gtk_window_set_position(GTK_WINDOW(window), GTK_WIN_POS_CENTER);

        GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
        gtk_container_add(GTK_CONTAINER(window), box);

        GtkWidget *label_cpu = gtk_label_new("");
        GtkWidget *label_ram = gtk_label_new("");
        GtkWidget *label_fan = gtk_label_new("");

        gtk_box_pack_start(GTK_BOX(box), label_cpu, TRUE, TRUE, 5);
        gtk_box_pack_start(GTK_BOX(box), label_ram, TRUE, TRUE, 5);
        gtk_box_pack_start(GTK_BOX(box), label_fan, TRUE, TRUE, 5);

        GtkWidget *labels[] = { label_cpu, label_ram, label_fan };

        g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

        g_timeout_add(1000, update_labels, labels);

        gtk_widget_show_all(window);
        gtk_main();
    }

    // ===== HEADLESS MODE =====
    else {
        while (true) {
            std::cout << get_cpu_temp() << " | "
                      << get_ram_usage() << " | "
                      << get_fan_status()
                      << std::endl;

            std::this_thread::sleep_for(std::chrono::seconds(5));
        }
    }

    return 0;
}
