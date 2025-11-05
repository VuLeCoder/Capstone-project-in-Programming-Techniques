#include <gtk/gtk.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

// --------------------------------------------- biến đặc biệt -----------------------------------------------------------------------------------
typedef struct
{
    int Flight;
    char Airlines[100];
    char From[100];
    char To[100];
    char Date[100];
    int Seat;
    char Time[100];
    double Price;
}ticket;

typedef struct
{
    GtkWidget *first;
    GtkWidget *second;
    GtkWidget *third;
}pair_char;

int flight_num;

// --------------------------------------------- file -----------------------------------------------------------------------------------

void FLIGHT_NUM_READ()
{
    FILE *f = fopen("Num.txt","r");
    fscanf(f,"%d",&flight_num);
    fclose(f);
}

void FLIGHT_NUM_WRITE()
{
    FILE *tf = fopen("temp.txt","w");
    fprintf(tf,"%d",flight_num);
    fclose(tf);

    remove("Num.txt");
    rename("temp.txt","Num.txt");
}

// --------------------------------------------- GtkWidget -----------------------------------------------------------------------------------
GtkWidget *window;
GtkWidget *win_admin;
GtkWidget *win_guess;

GtkWidget *entry_login_password;
GtkWidget *entry_login_name;

GtkWidget *entry_airlines_name;
GtkWidget *entry_from;
GtkWidget *entry_to;
GtkWidget *entry_date;
GtkWidget *entry_seat;
GtkWidget *entry_time;
GtkWidget *entry_price;


// --------------------------------------------- Các chức năng -----------------------------------------------------------------------------------
void login_is_clicked(GtkButton *button, gpointer user_data);
void sign_up_is_clicked(GtkButton *button, gpointer user_data);

void admin_permission(const char *name);
void log_out_is_clicked_admin(GtkWidget *widget, gpointer data);
void add_new_flight(GtkWidget *widget, gpointer data);
void delete_flight(GtkWidget *widget, gpointer data);
void delay_flight(GtkWidget *widget, gpointer data);

void guess_permission(const char *name);
void log_out_is_clicked_guess(GtkWidget *widget, gpointer data);
void search_a_flight(GtkWidget *widget, gpointer data);
void on_flight_button_clicked(GtkWidget *widget, gpointer data);
void return_button_is_clicked(GtkWidget *widget, gpointer data);
void destroy_win_flight_info(GtkWidget *widget, gpointer data);
void seat_button_clicked(GtkWidget *widget, gpointer data);

//--------------------------------------------- code here -----------------------------------------------------------------------------------
int main(int argc, char *argv[]) 
{
    FLIGHT_NUM_READ();

    gtk_init(&argc, &argv);

    GtkWidget *grid;
    GtkWidget *login;
    GtkWidget *login_button;
    GtkWidget *sign_up_button;
    GtkWidget *label_login;
    GtkWidget *label_password;
    GtkWidget *quit_button;

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Bán vé máy bay online");
    gtk_window_set_default_size(GTK_WINDOW(window), 800, 600);
    gtk_window_set_resizable(GTK_WINDOW(window), FALSE);
    gtk_container_set_border_width(GTK_CONTAINER(window), 100);

    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 10);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 10);
    gtk_container_add(GTK_CONTAINER(window), grid);

    gtk_widget_set_halign(grid, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(grid, GTK_ALIGN_CENTER);

    GtkWidget *box_label = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 3);
    gtk_grid_attach(GTK_GRID(grid), box_label, 0, 0, 4, 1);
    GtkWidget *hello_label = gtk_label_new("Đại lý bán vé máy bay A");
    gtk_box_pack_start(GTK_BOX(box_label),hello_label,TRUE,TRUE,1);

    label_login = gtk_label_new("Tên đăng nhập :");
    gtk_grid_attach(GTK_GRID(grid), label_login, 0, 2, 1, 1);

    entry_login_name = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(entry_login_name), 50);
    gtk_widget_set_size_request(entry_login_name, 200, -1);
    gtk_grid_attach(GTK_GRID(grid), entry_login_name, 1, 2, 2, 1);

    label_password = gtk_label_new("Mật khẩu :");
    gtk_grid_attach(GTK_GRID(grid), label_password, 0, 3, 1, 1);

    entry_login_password = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(entry_login_password), 10);
    gtk_widget_set_size_request(entry_login_password, 200, -1);
    gtk_grid_attach(GTK_GRID(grid), entry_login_password, 1, 3, 2, 1);

    login_button = gtk_button_new_with_label("Đăng nhập");
    gtk_widget_set_size_request(login_button, 100, 30);
    g_signal_connect(login_button, "clicked", G_CALLBACK(login_is_clicked), NULL);
    gtk_grid_attach(GTK_GRID(grid), login_button, 0, 4, 1, 1);

    sign_up_button = gtk_button_new_with_label("Đăng ký");
    gtk_widget_set_size_request(sign_up_button, 100, 30);
    g_signal_connect(sign_up_button, "clicked", G_CALLBACK(sign_up_is_clicked), NULL);
    gtk_grid_attach(GTK_GRID(grid), sign_up_button, 1, 4, 1, 1);

    quit_button = gtk_button_new_with_label("Thoát");
    gtk_widget_set_size_request(quit_button, 100, 30);
    g_signal_connect(quit_button, "clicked", G_CALLBACK(gtk_main_quit), NULL);
    gtk_grid_attach(GTK_GRID(grid), quit_button, 3, 4, 1, 1);

    gtk_widget_show_all(window);

    gtk_main();

    FLIGHT_NUM_WRITE();

    return 0;
}

void sign_up_is_clicked(GtkButton *button, gpointer user_data)
{
    const char *login_name = gtk_entry_get_text(GTK_ENTRY(entry_login_name));
    const char *login_password = gtk_entry_get_text(GTK_ENTRY(entry_login_password));

    if(strlen(login_name) == 0 || strlen(login_password) == 0)
    {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(window),
                GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                "Hãy điền đủ các ô.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);

        return;
    }

    FILE *file = fopen("account.txt","r");
    char user[100],password[100];
    int found = 0;
    while(fscanf(file,"%s %s",user,password)!=EOF)
    {
        if(strcmp(user, login_name) == 0)
        {
            found = 1;
            break;
        }
    }
    fclose(file);

    if(found == 1)
    {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(window),
                GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                "Đăng ký không thành công : Tên tài khoản đã tồn tại.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }
    else
    {
        FILE *file = fopen("account.txt","a");
        fprintf(file, "%s %s\n", login_name, login_password);
        fclose(file);

        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(window),
                GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                "Đăng ký thành công.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }
    
    gtk_entry_set_text(GTK_ENTRY(entry_login_name), "");
    gtk_entry_set_text(GTK_ENTRY(entry_login_password), "");
}

void login_is_clicked(GtkButton *button, gpointer user_data)
{
    const char *login_name = gtk_entry_get_text(GTK_ENTRY(entry_login_name));
    const char *login_password = gtk_entry_get_text(GTK_ENTRY(entry_login_password));

    if(strlen(login_name) == 0 || strlen(login_password) == 0)
    {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(window),
                GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                "Hãy điền đủ các ô.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);

        return;
    }

    if(strcmp(login_name, "admin") == 0 && strcmp(login_password, "1") == 0) 
        admin_permission("Admin");
        
    else
    {
        FILE *f = fopen("account.txt","r");
        char user[100],password[100];
        int found = 0;
        while(fscanf(f,"%s %s",user,password)!=EOF)
        {
            if(strcmp(user, login_name)==0 && strcmp(password, login_password)==0)
            {
                found=1;
                guess_permission(login_name);
            }
        }

        if(found == 0) 
        {
        	// gtk_label_set_text(GTK_LABEL(error_label), "Sai tài khoản hoặc mật khẩu!");
           GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(window),
               GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
               "Sai tài khoản hoặc mật khẩu! \n     Vui lòng thử lại.");
           gtk_dialog_run(GTK_DIALOG(dialog));
           gtk_widget_destroy(dialog);
        }
    }

    gtk_entry_set_text(GTK_ENTRY(entry_login_name), "");
    gtk_entry_set_text(GTK_ENTRY(entry_login_password), "");
}

// Giao diện admin
void admin_permission(const char *name)
{
    gtk_widget_hide(window);

    win_admin = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win_admin), "Admin");
    gtk_window_set_default_size(GTK_WINDOW(win_admin), 800, 600);
    gtk_window_set_resizable(GTK_WINDOW(win_admin), FALSE);
    gtk_container_set_border_width(GTK_CONTAINER(win_admin), 100);

    g_signal_connect(win_admin, "destroy", G_CALLBACK(log_out_is_clicked_admin), NULL);

// Create a grid and center it within the window
    GtkWidget *grid1 = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid1), 20);
    gtk_grid_set_column_spacing(GTK_GRID(grid1), 10);
    gtk_widget_set_halign(grid1, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(grid1, GTK_ALIGN_CENTER);
    gtk_container_add(GTK_CONTAINER(win_admin), grid1);

// tên chào mừng
    GtkWidget *grid2 = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid1), 2);
    gtk_grid_set_column_spacing(GTK_GRID(grid1), 10);
    gtk_grid_attach(GTK_GRID(grid1), grid2, 0, 0, 4, 1);

    GtkWidget *label_hello = gtk_label_new("Chào mừng ");
    gtk_grid_attach(GTK_GRID(grid2), label_hello, 1, 0, 1, 1);

    GtkWidget *label_name = gtk_label_new(name);
    gtk_grid_attach(GTK_GRID(grid2), label_name, 2, 0, 2, 1);

    GtkWidget *label_NULL = gtk_label_new("");
    gtk_grid_attach(GTK_GRID(grid2), label_NULL, 0, 1, 1, 1);

// đăng xuất
    GtkWidget *button_log_out = gtk_button_new_with_label("Đăng xuất");
    gtk_widget_set_size_request(button_log_out, 100, 30);
    g_signal_connect(button_log_out, "clicked", G_CALLBACK(log_out_is_clicked_admin), NULL);
    gtk_grid_attach(GTK_GRID(grid2), button_log_out, 4, 0, 1, 1);

// Thêm vé máy bay
    // Số hiệu chuyến bay

    // Hãng
    GtkWidget *label_airlines_name = gtk_label_new("Hãng máy bay : ");
    gtk_grid_attach(GTK_GRID(grid1), label_airlines_name, 0, 2, 1, 1);

    entry_airlines_name = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(entry_airlines_name), 50);
    gtk_widget_set_size_request(entry_airlines_name, 200, -1);
    gtk_grid_attach(GTK_GRID(grid1), entry_airlines_name, 1, 2, 2, 1);

    // Bay từ 
    GtkWidget *label_from_name = gtk_label_new("Bay từ : ");
    gtk_grid_attach(GTK_GRID(grid1), label_from_name, 0, 3, 1, 1);

    entry_from = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(entry_from), 50);
    gtk_widget_set_size_request(entry_from, 200, -1);
    gtk_grid_attach(GTK_GRID(grid1), entry_from, 1, 3, 2, 1);

    // Đến
    GtkWidget *label_to_name = gtk_label_new("Đến : ");
    gtk_grid_attach(GTK_GRID(grid1), label_to_name, 0, 4, 1, 1);

    entry_to = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(entry_to), 50);
    gtk_widget_set_size_request(entry_to, 200, -1);
    gtk_grid_attach(GTK_GRID(grid1), entry_to, 1, 4, 2, 1);

    // Ngày bay
    GtkWidget *label_date = gtk_label_new("Ngày khởi hành : ");
    gtk_grid_attach(GTK_GRID(grid1), label_date, 0, 5, 1, 1);

    entry_date = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(entry_date), 50);
    gtk_widget_set_size_request(entry_date, 200, -1);
    gtk_grid_attach(GTK_GRID(grid1), entry_date, 1, 5, 2, 1);

    // Số ghế ngồi
    GtkWidget *label_seat = gtk_label_new("Số ghế : ");
    gtk_grid_attach(GTK_GRID(grid1), label_seat, 0, 6, 1, 1);

    entry_seat = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(entry_seat), 50);
    gtk_widget_set_size_request(entry_seat, 200, -1);
    gtk_grid_attach(GTK_GRID(grid1), entry_seat, 1, 6, 2, 1);

    // Giờ bay
    GtkWidget *label_time = gtk_label_new("Giờ khởi hành : ");
    gtk_grid_attach(GTK_GRID(grid1), label_time, 0, 7, 1, 1);

    entry_time = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(entry_time), 50);
    gtk_widget_set_size_request(entry_time, 200, -1);
    gtk_grid_attach(GTK_GRID(grid1), entry_time, 1, 7, 2, 1);

    // Giá vé 
    GtkWidget *label_price = gtk_label_new("Giá Vé 1 ghế : ");
    gtk_grid_attach(GTK_GRID(grid1), label_price, 0, 8, 1, 1);

    entry_price = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(entry_price), 50);
    gtk_widget_set_size_request(entry_price, 200, -1);
    gtk_grid_attach(GTK_GRID(grid1), entry_price, 1, 8, 2, 1);

    // Nút thêm chuyến bay
    GtkWidget *button_add = gtk_button_new_with_label("Thêm chuyến bay");
    gtk_widget_set_size_request(button_add, 300, 30);
    g_signal_connect(button_add, "clicked", G_CALLBACK(add_new_flight), NULL);
    gtk_grid_attach(GTK_GRID(grid1), button_add, 0, 9, 3, 1);

// Xóa chuyến bay - theo số hiệu
    GtkWidget *label_NULL1 = gtk_label_new("----------------------");
    gtk_grid_attach(GTK_GRID(grid1), label_NULL1, 0, 10, 3, 1);

    GtkWidget *label_delete_flight = gtk_label_new("Nhập số hiệu chuyến bay : ");
    gtk_grid_attach(GTK_GRID(grid1), label_delete_flight, 0, 11, 1, 1);

    GtkWidget *entry_delete = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(entry_delete), 50);
    gtk_widget_set_size_request(entry_delete, 200, -1);
    gtk_grid_attach(GTK_GRID(grid1), entry_delete, 1, 11, 2, 1);

    // Nút xóa chuyến bay
    GtkWidget *button_delete = gtk_button_new_with_label("Xóa chuyến bay");
    gtk_widget_set_size_request(button_delete, 300, 30);
    g_signal_connect(button_delete, "clicked", G_CALLBACK(delete_flight), (gpointer)entry_delete);
    gtk_grid_attach(GTK_GRID(grid1), button_delete, 0, 12, 3, 1);

// Hoãn giờ bay - theo số hiệu (lùi giờ bay)
    GtkWidget *label_NULL2 = gtk_label_new("----------------------");
    gtk_grid_attach(GTK_GRID(grid1), label_NULL2, 0, 13, 3, 1);

    GtkWidget *label_delay_flight = gtk_label_new("Nhập số hiệu chuyến bay : ");
    gtk_grid_attach(GTK_GRID(grid1), label_delay_flight, 0, 14, 1, 1);

    GtkWidget *entry_delay_num = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(entry_delay_num), 50);
    gtk_widget_set_size_request(entry_delay_num, 200, -1);
    gtk_grid_attach(GTK_GRID(grid1), entry_delay_num, 1, 14, 2, 1);

    GtkWidget *label_delay = gtk_label_new("Nhập giờ hoãn : ");
    gtk_grid_attach(GTK_GRID(grid1), label_delay, 0, 15, 1, 1);

    GtkWidget *entry_delay = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(entry_delay), 50);
    gtk_widget_set_size_request(entry_delay, 200, -1);
    gtk_grid_attach(GTK_GRID(grid1), entry_delay, 1, 15, 2, 1);

    pair_char *pair = g_new(pair_char, 1);
    pair->first = entry_delay_num;
    pair->second = entry_delay;
    // Nút hoãn
    GtkWidget *button_delay = gtk_button_new_with_label("Hoãn giờ bay");
    gtk_widget_set_size_request(button_delay, 300, 30);
    g_signal_connect(button_delay, "clicked", G_CALLBACK(delay_flight), pair);
    gtk_grid_attach(GTK_GRID(grid1), button_delay, 0, 16, 3, 1);

    gtk_widget_show_all(win_admin);
}

void log_out_is_clicked_admin(GtkWidget *widget, gpointer data)
{
    gtk_widget_destroy(win_admin);
    gtk_widget_show_all(window);
}

void add_new_flight(GtkWidget *widget, gpointer data)
{
    const char *airlines_name = gtk_entry_get_text(GTK_ENTRY(entry_airlines_name));
    const char *from = gtk_entry_get_text(GTK_ENTRY(entry_from));
    const char *to = gtk_entry_get_text(GTK_ENTRY(entry_to));
    const char *seat = gtk_entry_get_text(GTK_ENTRY(entry_seat));
    const char *date = gtk_entry_get_text(GTK_ENTRY(entry_date));
    const char *time = gtk_entry_get_text(GTK_ENTRY(entry_time));
    const char *price = gtk_entry_get_text(GTK_ENTRY(entry_price));

    if(strlen(airlines_name) == 0 || strlen(from) == 0 || strlen(to) == 0 || strlen(seat) == 0 || strlen(date) == 0 || strlen(time) == 0 || strlen(price) == 0)
    {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(win_admin),
                GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                "Hãy điền đủ các ô.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);

        return ;
    }

    char *endptr;
    double seat_price = strtod(price, &endptr);
    int seat_num = atoi(seat);
    int flight = flight_num;
    flight_num++;

    FILE *file = fopen("flight.txt", "a");
    if (file == NULL)
    {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(win_admin),
                GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                "Không có file đó.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }

    fprintf(file, "%d %s %s %s %s %s %d %lf\n", flight, airlines_name, from ,to ,date ,time, seat_num, seat_price);

    GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(win_admin),
                GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
                "Đã thêm thành công.");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);

    fclose(file);

    gtk_entry_set_text(GTK_ENTRY(entry_airlines_name),"");
    gtk_entry_set_text(GTK_ENTRY(entry_from),"");
    gtk_entry_set_text(GTK_ENTRY(entry_to),"");
    gtk_entry_set_text(GTK_ENTRY(entry_seat),"");
    gtk_entry_set_text(GTK_ENTRY(entry_date),"");
    gtk_entry_set_text(GTK_ENTRY(entry_time),"");
    gtk_entry_set_text(GTK_ENTRY(entry_price),"");
}

void delete_flight(GtkWidget *widget, gpointer data)
{
    const char *delete_flight = gtk_entry_get_text(GTK_ENTRY(data));
    int delete_num = atoi(delete_flight);
    bool found = FALSE;
    ticket a;

    FILE *file = fopen("flight.txt", "r");
    FILE *temp_file = fopen("temp.txt", "w");
    while(fscanf(file, "%d %s %s %s %s %s %d %lf", &a.Flight, a.Airlines, a.From ,a.To ,a.Date ,a.Time, &a.Seat, &a.Price) != EOF)
    {   
        if(a.Flight != delete_num)
            fprintf(temp_file, "%d %s %s %s %s %s %d %.3lf\n", a.Flight, a.Airlines, a.From ,a.To ,a.Date ,a.Time, a.Seat, a.Price);
        
        else found = TRUE;
    }
    fclose(file);
    fclose(temp_file);

    remove("flight.txt");
    rename("temp.txt", "flight.txt");

    if(!found)
    {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(win_admin),
                GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                "Không chuyến bay nào có số hiệu đó.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }

    GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(win_admin),
            GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
            "Đã xóa chuyến bay mang số hiệu đó.");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
    return;
    
}

void delay_flight(GtkWidget *widget, gpointer data)
{
    pair_char *delay = (pair_char*) data;
    const char *flight_delay = gtk_entry_get_text(GTK_ENTRY(delay->first));
    const char *time_delay = gtk_entry_get_text(GTK_ENTRY(delay->second));

    int flight = atoi(flight_delay);
    bool found = FALSE;
    ticket a;

    FILE *file = fopen("flight.txt", "r");
    FILE *temp_file = fopen("temp.txt", "w");
    while(fscanf(file, "%d %s %s %s %s %s %d %lf", &a.Flight, a.Airlines, a.From ,a.To ,a.Date ,a.Time, &a.Seat, &a.Price) != EOF)
    {   
        if(a.Flight != flight)
            fprintf(temp_file, "%d %s %s %s %s %s %d %.3lf\n", a.Flight, a.Airlines, a.From ,a.To ,a.Date ,a.Time, a.Seat, a.Price);
        
        else
        {
            found = TRUE;
            fprintf(temp_file, "%d %s %s %s %s %s %d %.3lf\n", a.Flight, a.Airlines, a.From ,a.To ,a.Date ,time_delay, a.Seat, a.Price);
        }
    }
    fclose(file);
    fclose(temp_file);

    remove("flight.txt");
    rename("temp.txt", "flight.txt");

    if(!found)
    {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(win_admin),
                GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                "Không chuyến bay nào có số hiệu đó.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }

    GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(win_admin),
            GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
            "Đã thay đổi giờ khởi hành chuyến bay mang số hiệu đó.");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
    return;
}

// giao diện khách
void guess_permission(const char *name)
{
    gtk_widget_hide(window);

    win_guess = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win_guess), "Đại lý bán vé máy bay A");
    gtk_window_set_default_size(GTK_WINDOW(win_guess), 1000, 800);
    gtk_window_set_resizable(GTK_WINDOW(win_guess), FALSE);
    gtk_container_set_border_width(GTK_CONTAINER(win_guess), 100);

    g_signal_connect(win_guess, "destroy", G_CALLBACK(log_out_is_clicked_guess), NULL);

    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 30);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 20);
    gtk_container_add(GTK_CONTAINER(win_guess), grid);

    gtk_widget_set_halign(grid, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(grid, GTK_ALIGN_CENTER);

// Lời chào
    GtkWidget *hello_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_grid_attach(GTK_GRID(grid), hello_box, 0, 0, 5, 1);

    char hello[100];
    snprintf(hello, sizeof(hello), "Xin chào quý khách : %s", name);
    GtkWidget *label_hello = gtk_label_new(hello);
    gtk_box_pack_start(GTK_BOX(hello_box), label_hello, FALSE, FALSE, 0);

    GtkWidget *log_out_button = gtk_button_new_with_label("Đăng xuất");
    gtk_widget_set_size_request(log_out_button, 100, 30);
    g_signal_connect(log_out_button, "clicked", G_CALLBACK(log_out_is_clicked_guess), NULL);
    gtk_grid_attach(GTK_GRID(grid), log_out_button, 6, 0, 1, 1);

// Tạo thanh tìm kiếm 
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_grid_attach(GTK_GRID(grid), box, 0, 1, 5, 1);

    GtkWidget *grid_search = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid_search), 5);
    gtk_grid_set_column_spacing(GTK_GRID(grid_search), 5);
    gtk_box_pack_start(GTK_BOX(box), grid_search, TRUE, TRUE, 0);

    // tên : 
    GtkWidget *label_search = gtk_label_new("Tìm kiếm máy bay theo điểm đi, đến, ngày khởi hành");
    gtk_grid_attach(GTK_GRID(grid_search), label_search, 0, 0, 3, 1);

    // điểm đi
    GtkWidget *label_from_name = gtk_label_new("Điểm đi : ");
    gtk_grid_attach(GTK_GRID(grid_search), label_from_name, 0, 1, 1, 1);

    GtkWidget *entry_from_name = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(entry_from_name), 50);
    gtk_widget_set_size_request(entry_from_name, 200, -1);
    gtk_grid_attach(GTK_GRID(grid_search), entry_from_name, 1, 1, 2, 1);

    // điểm đến
    GtkWidget *label_to_name = gtk_label_new("Điểm đến : ");
    gtk_grid_attach(GTK_GRID(grid_search), label_to_name, 0, 2, 1, 1);

    GtkWidget *entry_to_name = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(entry_to_name), 50);
    gtk_widget_set_size_request(entry_to_name, 200, -1);
    gtk_grid_attach(GTK_GRID(grid_search), entry_to_name, 1, 2, 2, 1);

    // ngày khởi hành
    GtkWidget *label_date_name = gtk_label_new("Ngày khởi hành : ");
    gtk_grid_attach(GTK_GRID(grid_search), label_date_name, 0, 3, 1, 1);

    GtkWidget *entry_date_name = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(entry_date_name), 50);
    gtk_widget_set_size_request(entry_date_name, 200, -1);
    gtk_grid_attach(GTK_GRID(grid_search), entry_date_name, 1, 3, 2, 1);

    pair_char *pair = g_new(pair_char, 1);
    pair->first = entry_from_name;
    pair->second = entry_to_name;
    pair->third = entry_date_name;

    // Nút tìm kiếm
    GtkWidget *find_button = gtk_button_new_with_label("Tìm kiếm");
    gtk_widget_set_size_request(find_button, 100, 30);
    g_signal_connect(find_button, "clicked", G_CALLBACK(search_a_flight), pair);
    gtk_grid_attach(GTK_GRID(grid_search), find_button, 4, 0, 1, 1);

// Tao danh sách chuyến bay
    // Tạo thanh trượt
    GtkWidget *list_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_grid_attach(GTK_GRID(grid), list_box, 0, 4, 20, 15);

    GtkWidget *scroll_window = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_window), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_box_pack_start(GTK_BOX(list_box), scroll_window, TRUE, TRUE, 0);

    // Tạo danh sách 
    GtkWidget *flight_list = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(scroll_window), flight_list);

    ticket *a = (ticket*)malloc(1000*sizeof(ticket));
    bool found = FALSE;
    int i=0;

    FILE *file = fopen("flight.txt","r");
    while(fscanf(file, "%d %s %s %s %s %s %d %lf", &(a+i)->Flight, (a+i)->Airlines, (a+i)->From ,(a+i)->To ,(a+i)->Date ,(a+i)->Time, &(a+i)->Seat, &(a+i)->Price) != EOF)
    {
        found = TRUE;

        char flight_button_label[500];
        snprintf(flight_button_label, sizeof(flight_button_label), 
            "Số hiệu : %d -- Hãng : %s -- Bay từ %s đến %s --- Giá vé : %.3lf", 
            (a+i)->Flight, (a+i)->Airlines, (a+i)->From , (a+i)->To , (a+i)->Price);
        
        GtkWidget *flight_button = gtk_button_new_with_label(flight_button_label);
        g_signal_connect(flight_button, "clicked", G_CALLBACK(on_flight_button_clicked), (a+i));
        gtk_box_pack_start(GTK_BOX(flight_list), flight_button, FALSE, FALSE, 0);
        i++;
    }
    fclose(file);

    if(!found)
    {
        GtkWidget *label_info = gtk_label_new("Tạm thời không có chuyến bay nào");
        gtk_box_pack_start(GTK_BOX(flight_list), label_info, FALSE, FALSE, 0);
    }

    gtk_widget_show_all(win_guess);
}

void log_out_is_clicked_guess(GtkWidget *widget, gpointer data)
{
    gtk_widget_destroy(win_guess);
    gtk_widget_show_all(window);
}

void search_a_flight(GtkWidget *widget, gpointer data)
{
    pair_char *search_flight = (pair_char*) data;
    const char *flight_from = gtk_entry_get_text(GTK_ENTRY(search_flight->first));
    const char *flight_to = gtk_entry_get_text(GTK_ENTRY(search_flight->second));
    const char *flight_date = gtk_entry_get_text(GTK_ENTRY(search_flight->third));

// Tạo cửa sổ mới
    GtkWidget *win_search = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win_search), "Đại lý bán vé máy bay A");
    gtk_window_set_default_size(GTK_WINDOW(win_search), 800, 600);
    gtk_window_set_resizable(GTK_WINDOW(win_search), FALSE);
    gtk_container_set_border_width(GTK_CONTAINER(win_search), 100);

    g_signal_connect(win_search, "destroy", G_CALLBACK(return_button_is_clicked), win_search);

    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 15);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 20);
    gtk_container_add(GTK_CONTAINER(win_search), grid);

    gtk_widget_set_halign(grid, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(grid, GTK_ALIGN_CENTER);

    // Thông báo
    GtkWidget *info_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_grid_attach(GTK_GRID(grid), info_box, 0, 0, 5, 3);

    GtkWidget *label_info = gtk_label_new("Các chuyến bay theo yêu cầu : \n");
    gtk_box_pack_start(GTK_BOX(info_box), label_info, TRUE, TRUE, 0);

    char flight_request[500];
    snprintf(flight_request, sizeof(flight_request), 
            "Bay từ  %s --> đến  %s \nNgày khởi hành : %s ", 
            flight_from, flight_to, flight_date);
    GtkWidget *label_request = gtk_label_new(flight_request);
    gtk_box_pack_end(GTK_BOX(info_box), label_request, TRUE, TRUE, 0);

    GtkWidget *return_button = gtk_button_new_with_label("Quay lại");
    gtk_widget_set_size_request(return_button, 100, 30);
    g_signal_connect(return_button, "clicked", G_CALLBACK(return_button_is_clicked), win_search);
    gtk_grid_attach(GTK_GRID(grid), return_button, 6, 0, 1, 1);

    // Tạo hộp và thanh lăn cho các chuyến bay phù hợp
    GtkWidget *list_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_grid_attach(GTK_GRID(grid), list_box, 0, 4, 10, 15);

    GtkWidget *scroll_window = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_window), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_box_pack_start(GTK_BOX(list_box), scroll_window, TRUE, TRUE, 0);

    GtkWidget *flight_list = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(scroll_window), flight_list);

// Tìm các chuyến bay hợp lý
    ticket *a = (ticket*)malloc(1000*sizeof(ticket));
    int i=0;
    bool found = FALSE;
    FILE *file = fopen("flight.txt","r");
    while(fscanf(file, "%d %s %s %s %s %s %d %lf", &(a+i)->Flight, (a+i)->Airlines, (a+i)->From ,(a+i)->To ,(a+i)->Date ,(a+i)->Time, &(a+i)->Seat, &(a+i)->Price) != EOF)
    {
        if(strcmp(flight_from,(a+i)->From) == 0 && strcmp(flight_to,(a+i)->To) == 0 && strcmp(flight_date,(a+i)->Date) == 0)
        {
            found = TRUE;
            // Tạo danh sách chuyến bay 0 1 
            char flight_button_label[500];
            snprintf(flight_button_label, sizeof(flight_button_label), 
                "Số hiệu : %d -- Hãng : %s -- Giờ khởi hành : %s --- Giá vé : %.3lf", 
                (a+i)->Flight, (a+i)->Airlines, (a+i)->Time, (a+i)->Price);
            
            GtkWidget *flight_button = gtk_button_new_with_label(flight_button_label);
            g_signal_connect(flight_button, "clicked", G_CALLBACK(on_flight_button_clicked), (a+i));
            gtk_box_pack_start(GTK_BOX(flight_list), flight_button, FALSE, FALSE, 0);
        }
        i++;
    }
    fclose(file);


    if(!found)
    {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(win_guess),
                GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
                "Xin lỗi quý khách. \n      Tạm thời chưa có chuyến bay theo yêu cầu");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        
        return;
    }

    gtk_widget_hide(win_guess);
    gtk_widget_show_all(win_search);

}

void return_button_is_clicked(GtkWidget *widget, gpointer data)
{
    gtk_widget_destroy(GTK_WIDGET(data));
    gtk_widget_show_all(win_guess);
}

void on_flight_button_clicked(GtkWidget *widget, gpointer data)
{
    ticket *a = (ticket*)data;

// Tạo cửa sổ mới
    GtkWidget *win_flight_info = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win_flight_info), "Đại lý bán vé máy bay A");
    gtk_window_set_default_size(GTK_WINDOW(win_flight_info), 800, 600);
    gtk_window_set_resizable(GTK_WINDOW(win_flight_info), FALSE);
    gtk_container_set_border_width(GTK_CONTAINER(win_flight_info), 100);

    g_signal_connect(win_flight_info, "destroy", G_CALLBACK(destroy_win_flight_info), win_flight_info);

    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 15);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 30);
    gtk_container_add(GTK_CONTAINER(win_flight_info), grid);

    gtk_widget_set_halign(grid, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(grid, GTK_ALIGN_CENTER);

// Thông báo về thông tin chuyến bay
    GtkWidget *info_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_grid_attach(GTK_GRID(grid), info_box, 0, 0, 5, 5);

    GtkWidget *grid_info = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid_info), 5);
    gtk_grid_set_column_spacing(GTK_GRID(grid_info), 4);
    gtk_box_pack_start(GTK_BOX(info_box), grid_info, TRUE, TRUE, 0);

    char label_info[100];
    snprintf(label_info, sizeof(label_info), "Số hiệu chuyến bay : %d", a->Flight);
    GtkWidget *label_airline = gtk_label_new(label_info);
    gtk_widget_set_halign(label_airline, GTK_ALIGN_START);
    gtk_grid_attach(GTK_GRID(grid_info), label_airline, 0, 0, 2, 1);

    snprintf(label_info, sizeof(label_info), "Bay từ %s đến %s ", a->From, a->To);
    GtkWidget *label_from_to = gtk_label_new(label_info);
    gtk_widget_set_halign(label_from_to, GTK_ALIGN_START);
    gtk_grid_attach(GTK_GRID(grid_info), label_from_to, 0, 1, 2, 1);

    snprintf(label_info, sizeof(label_info), "Ngày khởi hành : %s ----- Giờ bay : %s ", a->Date, a->Time);
    GtkWidget *label_start = gtk_label_new(label_info);
    gtk_widget_set_halign(label_start, GTK_ALIGN_START);
    gtk_grid_attach(GTK_GRID(grid_info), label_start, 0, 3, 2, 1);

    snprintf(label_info, sizeof(label_info), "Hãng : %s ----- Giá vé : %.3lf", a->Airlines, a->Price);
    GtkWidget *label_price = gtk_label_new(label_info);
    gtk_widget_set_halign(label_price, GTK_ALIGN_START);
    gtk_grid_attach(GTK_GRID(grid_info), label_price, 0, 4, 2, 1);

    snprintf(label_info, sizeof(label_info), "-------------------------------");
    GtkWidget *label_NULL = gtk_label_new(label_info);
    gtk_grid_attach(GTK_GRID(grid_info), label_NULL, 0, 5, 2, 1);

// Tạo phần mua ghế
    // Tạo thanh trượt
    GtkWidget *list_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_grid_attach(GTK_GRID(grid), list_box, 0, 6, 6, 15);

    GtkWidget *scroll_window = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_window), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_box_pack_start(GTK_BOX(list_box), scroll_window, TRUE, TRUE, 0);

    // Tạo các nút về số ghế 
    GtkWidget *seat_list = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 10);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 20);
    gtk_container_add(GTK_CONTAINER(scroll_window), seat_list);

    int col=0;
    char seat_label[100];
    for(int i=0;i<=3;++i)
    {
        col=0;
        for(int j=i+1 ;j <= a->Seat ; j+=4)
        {
            snprintf(seat_label, sizeof(seat_label), "%d", j);
            GtkWidget *seat_button = gtk_button_new_with_label(seat_label);
            gtk_grid_attach(GTK_GRID(seat_list), seat_button, col++, i, 1, 1);
            g_signal_connect(seat_button, "clicked", G_CALLBACK(seat_button_clicked), GINT_TO_POINTER(j));
        }
    }

    gtk_widget_show_all(win_flight_info);
}

void destroy_win_flight_info(GtkWidget *widget, gpointer data)
{
    gtk_widget_destroy(GTK_WIDGET(data));
}

void seat_button_clicked(GtkWidget *widget, gpointer data)
{
    int seat_number = GPOINTER_TO_INT(data);
    g_print("Da mu ghe thu %d\n",seat_number);
}

//hello