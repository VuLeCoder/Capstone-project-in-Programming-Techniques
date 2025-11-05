#include <gtk/gtk.h>
#include <regex.h>

static void validate_email(GtkWidget *widget, gpointer data) {
    GtkEntry *entry = GTK_ENTRY(data);
    const gchar *text = gtk_entry_get_text(entry);
    regex_t regex;
    int ret;
    
    const char *pattern = "^[a-zA-Z0-9_.+-]+@[a-zA-Z0-9-]+\\.[a-zA-Z0-9-.]+$";
    ret = regcomp(&regex, pattern, REG_EXTENDED);
    if (ret) {
        g_print("Could not compile regex\n");
        return;
    }

    ret = regexec(&regex, text, 0, NULL, 0);
    if (!ret) {
        gtk_entry_set_text(entry, "Email is valid");
    } else if (ret == REG_NOMATCH) {
        gtk_entry_set_text(entry, "Invalid email format");
    } else {
        g_print("Regex match failed\n");
    }

    regfree(&regex);
}

static void activate(GtkApplication *app, gpointer user_data) {
    GtkWidget *window;
    GtkWidget *grid;
    GtkWidget *entry;
    GtkWidget *button;

    window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Input Validation Example");
    gtk_window_set_default_size(GTK_WINDOW(window), 300, 100);

    grid = gtk_grid_new();
    gtk_container_add(GTK_CONTAINER(window), grid);

    entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "Enter your email");
    gtk_grid_attach(GTK_GRID(grid), entry, 0, 0, 1, 1);

    button = gtk_button_new_with_label("Validate");
    g_signal_connect(button, "clicked", G_CALLBACK(validate_email), entry);
    gtk_grid_attach(GTK_GRID(grid), button, 1, 0, 1, 1);

    gtk_widget_show_all(window);
}

int main(int argc, char **argv) {
    GtkApplication *app;
    int status;

    app = gtk_application_new("org.gtk.example", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);

    return status;
}


// #include <gtk/gtk.h>

// void on_response(GtkDialog *dialog, gint response_id, gpointer user_data) {
//     if (response_id == GTK_RESPONSE_OK) {
//         g_print("OK button pressed\n");
//     } else if (response_id == GTK_RESPONSE_CANCEL) {
//         g_print("Cancel button pressed\n");
//     }
//     gtk_widget_destroy(GTK_WIDGET(dialog));
// }

// int main(int argc, char *argv[]) {
//     gtk_init(&argc, &argv);

//     GtkWidget *dialog;
//     dialog = gtk_message_dialog_new(NULL,
//                                     GTK_DIALOG_MODAL,
//                                     GTK_MESSAGE_QUESTION,
//                                     GTK_BUTTONS_OK_CANCEL,
//                                     "Do you want to proceed?");
//     gtk_window_set_title(GTK_WINDOW(dialog), "Title");

//     g_signal_connect(dialog, "response", G_CALLBACK(on_response), NULL);

//     gtk_widget_show_all(dialog);

//     gtk_main();

//     return 0;
// }


// void seat_button_clicked(GtkWidget *widget, gpointer data)
// {
//     ticket *x = (ticket*) data;
//     int day = today.DAY;
//     int month = today.MONTH;
//     int year = today.YEAR;
//     int hour = today.HOUR;
//     int minute = today.MINUTE;

//     char file_name[100];
//     strcpy(file_name, user_login_name);
//     strcat(file_name, ".txt");

//     bool found = FALSE;
//     char name_null[50];
//     ticket a;
//     DATE d;

//     // while(fscanf(file, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d", &d.DAY, &d.MONTH, &d.YEAR, &d.HOUR, &d.MINUTE, name_null, &a.Flight, a.Airlines, a.From ,a.To ,a.Date ,a.Time, &a.Seat, &a.Price, &a.Status) != EOF)

//     FILE *file = fopen("buy_ticket.txt", "r");
//     while(fscanf(file, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d", &d.DAY, &d.MONTH, &d.YEAR, &d.HOUR, &d.MINUTE, name_null, &a.Flight, a.Airlines, a.From ,a.To ,a.Date ,a.Time, &a.Seat, &a.Price, &a.Status) != EOF)
//     {
//         if(x->Flight == a.Flight && a.Seat == x->Seat)
//         {
//             if(a.Status == 1)
//                 found = TRUE;
//             else
//                 found = FALSE;
//         }
//     }
//     fclose(file);

//     if(!found)
//     {
//         x->Status = 1;
//         FILE *file = fopen(file_name, "a");
//         fprintf(file, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d\n", day, month, year, hour, minute, user_login_name, x->Flight, x->Airlines, x->From ,x->To ,x->Date ,x->Time, x->Seat, x->Price, x->Status);
//         fclose(file);

//         FILE *file_buy = fopen("buy_ticket.txt", "a");
//         fprintf(file_buy, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d\n", day, month, year, hour, minute, user_login_name, x->Flight, x->Airlines, x->From ,x->To ,x->Date ,x->Time, x->Seat, x->Price, x->Status);
//         fclose(file_buy);

//         GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(win_flight_info),
//                 GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_CLOSE,
//                 "Đã mua vé thành công");
//         gtk_dialog_run(GTK_DIALOG(dialog));
//         gtk_widget_destroy(dialog);

//         return;
//     }

//     GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(win_flight_info),
//                 GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_CLOSE,
//                 "Vé đó đã bị mua");
//         gtk_dialog_run(GTK_DIALOG(dialog));
//         gtk_widget_destroy(dialog);
// }
