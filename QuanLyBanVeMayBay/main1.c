#include <gtk/gtk.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

// --------------------------------------------- biến đặc biệt -----------------------------------------------------------------------------------
typedef struct
{
    int YEAR;
    int MONTH;
    int DAY;
    int HOUR;
    int MINUTE;
}DATE;

typedef struct
{
    int Flight;            // Số hiệu chuyến bay - do chương trình tạo
    char Airlines[100];    // Hãng máy bay
    char From[100];        // Điểm đi của chuyến bay
    char To[100];          // Điểm đến của chuyển bay
    char Date[100];        // Ngày khỏi hành điền theo định dạng DD/MM/YYYY
    int Seat;              // Số ghế tối đa (với admin) -- Số ghế ngồi (với khách)
    char Time[100];        // Thời gian khởi hành
    double Price;          // Giá vé/1 ghế
    int Status;            // Trạng thái vé (với khách) 0 : trả || 1 : mua  
}ticket;

typedef struct
{
    GtkWidget *first;
    GtkWidget *second;
    GtkWidget *third;
}pair_char;

typedef struct
{
    char *first_user;
    char *second_password;
}pair_user;

typedef struct
{
    DATE *first_date;
    ticket *second_ticket;
}Combined;

int flight_num;
char user_login_name[100];
DATE today;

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

/*
Num.txt -- 1
account.txt -- %s %s
flight.txt -- %d %s %s %s %s %s %d %lf
temp.txt
buy_ticket.txt -- %d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d
revenue_history.txt -- %d %d %d %lf
*/

// --------------------------------------------- GtkWidget -----------------------------------------------------------------------------------
GtkWidget *window;
GtkWidget *win_admin;
GtkWidget *win_guess;
GtkWidget *win_flight_info;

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
void increase_font_size();
void login_is_clicked(GtkButton *button, gpointer user_data);
void sign_up_is_clicked(GtkButton *button, gpointer user_data);

void admin_permission(const char *name);
void log_out_is_clicked_admin(GtkWidget *widget, gpointer data);
void add_new_flight(GtkWidget *widget, gpointer data);
void add_new_flight_with_file(GtkWidget *widget, gpointer data);
void delete_flight(GtkWidget *widget, gpointer data);
void button_account_clicked(GtkWidget *widget, gpointer data);

void guess_permission(const char *name);
void log_out_is_clicked_guess(GtkWidget *widget, gpointer data);
void search_a_flight(GtkWidget *widget, gpointer data);
void on_flight_button_clicked(GtkWidget *widget, gpointer data);
void return_button_is_clicked(GtkWidget *widget, gpointer data);
void destroy_win_flight_info(GtkWidget *widget, gpointer data);
void seat_button_clicked(GtkWidget *widget, gpointer data);
void ticket_refund(GtkWidget *widget, gpointer data);

//--------------------------------------------- code here -----------------------------------------------------------------------------------
// Cập nhật thời gian --------------
gboolean update_time() 
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    today.YEAR = t->tm_year + 1900;
    today.MONTH = t->tm_mon + 1;
    today.DAY = t->tm_mday;
    today.HOUR = t->tm_hour;
    today.MINUTE = t->tm_min;

    return TRUE;
}

void switch_date(char date[], DATE *d)
{
    d->DAY = (date[0]-'0')*10 + date[1]-'0';
    d->MONTH = (date[3]-'0')*10 + date[4]-'0';
    d->YEAR = (date[6]-'0')*1000 + (date[7]-'0')*100 + (date[8]-'0')*10 + date[9]-'0';
}

void switch_time(char time[], DATE *d)
{
    d->HOUR = (time[0]-'0')*10 + time[1]-'0';
    d->MINUTE = (time[2]-'0')*10 + time[3]-'0';
}

int date_compare(DATE day)
{
    // return -2: thời gian < 30 ngày so với thời gian hiện tại
    // return -1: thời gian < th gian hiện tại 
    // return 0 : thời gian = th gian hiện tại 
    // return 1 : thời gian hiện tại < thời gian < thời gian hiện tại +2
    // return 2 : thời gian > th gian hiện tại (2 ngày) --> cho phép trả vé
    
    struct tm tm;
    tm.tm_mday = day.DAY;
    tm.tm_mon = day.MONTH - 1;
    tm.tm_year = day.YEAR - 1900; 
    time_t ticket_time = mktime(&tm);

    tm.tm_mday = today.DAY;
    tm.tm_mon = today.MONTH - 1;
    tm.tm_year = today.YEAR - 1900; 
    time_t today_time = mktime(&tm);

    double difference = difftime(ticket_time, today_time);
    double day_difference = difference/(60*60*24);

    double month_difference = (today.YEAR - day.YEAR)*12 + (today.MONTH - day.MONTH);
    if(today.DAY < day.DAY) month_difference-=1;

    if(month_difference > 30) return -2;
    if(day_difference > 2) return 2;
    if(day_difference > 0) return 1;
    if(difference == 0) return 0;
    return -1; 
}

    // ???
bool time_compare(DATE day)
{
    // return 0: giờ của vé < giờ hiện tại + 2 giờ
    // return 1: giờ của vé > giờ hiện tại 2 giờ

    int check = date_compare(day);
    if(check == 1) day.HOUR = day.HOUR + 24;

    int hour = today.HOUR;
    int minute = today.MINUTE;

    g_print("%d %d %d %d\n",day.HOUR, day.MINUTE, today.HOUR, today.MINUTE);

    int dif = (day.HOUR*60+day.MINUTE) - (hour*60+minute);
    if(dif >= 120) return TRUE;
    return FALSE;
}

// Giao diện chính --------------
int main(int argc, char *argv[]) 
{
    FLIGHT_NUM_READ();
    gtk_init(&argc, &argv);

//Tăng cỡ chữ
    increase_font_size();

// Cập nhật thời gian
    g_timeout_add(1000, update_time, NULL);

// Của sổ đăng nhập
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

void increase_font_size()
{
    GtkCssProvider *cssProvider;
    GdkDisplay *display;
    GdkScreen *screen;

    cssProvider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(cssProvider,
                                    "* { font-size: 10pt; }",
                                    -1, NULL);

    display = gdk_display_get_default();
    screen = gdk_display_get_default_screen(display);

    gtk_style_context_add_provider_for_screen(screen,
                                              GTK_STYLE_PROVIDER(cssProvider),
                                              GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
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

    // lưu tên đăng nhập người dùng
    strcpy(user_login_name, login_name);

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

// Giao diện admin --------------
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
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 25);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 25);
    gtk_widget_set_halign(grid, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(grid, GTK_ALIGN_CENTER);
    gtk_container_add(GTK_CONTAINER(win_admin), grid);

    // tên chào mừng
    GtkWidget *grid2 = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid2), 2);
    gtk_grid_set_column_spacing(GTK_GRID(grid2), 10);
    gtk_grid_attach(GTK_GRID(grid), grid2, 0, 0, 4, 1);

    GtkWidget *label_hello = gtk_label_new("Chào mừng");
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

// Tạo note book
    GtkWidget *notebook = gtk_notebook_new();
    gtk_grid_attach(GTK_GRID(grid), notebook, 0, 2, 15, 10);

// Page 1 : chỉnh sửa vé : ----
    GtkWidget *tab_label = gtk_label_new("Chỉnh sửa vé máy bay");

    GtkWidget *grid1 = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid1), 15);
    gtk_grid_set_column_spacing(GTK_GRID(grid1), 10);
    gtk_widget_set_halign(grid1, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(grid1, GTK_ALIGN_CENTER);

    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), grid1, tab_label);

    label_NULL = gtk_label_new("----------------------");
    gtk_grid_attach(GTK_GRID(grid1), label_NULL, 0, 0, 4, 1);

    // Thêm vé máy bay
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

    // Thêm vé từ file 
    label_NULL = gtk_label_new("----------------------");
    gtk_grid_attach(GTK_GRID(grid1), label_NULL, 0, 10, 10, 1);

    GtkWidget *label_flight_file = gtk_label_new("Nhập tên file : ");
    gtk_grid_attach(GTK_GRID(grid1), label_flight_file, 0, 11, 1, 1);

    GtkWidget *entry_file = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(entry_file), 50);
    gtk_widget_set_size_request(entry_file, 200, -1);
    gtk_grid_attach(GTK_GRID(grid1), entry_file, 1, 11, 2, 1);

    button_add = gtk_button_new_with_label("Thêm chuyến bay");
    gtk_widget_set_size_request(button_add, 300, 30);
    g_signal_connect(button_add, "clicked", G_CALLBACK(add_new_flight_with_file), (gpointer)entry_file);
    gtk_grid_attach(GTK_GRID(grid1), button_add, 0, 12, 3, 1);

    // Xóa chuyến bay - theo số hiệu
    GtkWidget *label_NULL1 = gtk_label_new("----------------------");
    gtk_grid_attach(GTK_GRID(grid1), label_NULL1, 0, 13, 3, 1);

    GtkWidget *label_delete_flight = gtk_label_new("Nhập số hiệu chuyến bay : ");
    gtk_grid_attach(GTK_GRID(grid1), label_delete_flight, 0, 14, 1, 1);

    GtkWidget *entry_delete = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(entry_delete), 50);
    gtk_widget_set_size_request(entry_delete, 200, -1);
    gtk_grid_attach(GTK_GRID(grid1), entry_delete, 1, 14, 2, 1);

    // Nút xóa chuyến bay
    GtkWidget *button_delete = gtk_button_new_with_label("Xóa chuyến bay");
    gtk_widget_set_size_request(button_delete, 300, 30);
    g_signal_connect(button_delete, "clicked", G_CALLBACK(delete_flight), (gpointer)entry_delete);
    gtk_grid_attach(GTK_GRID(grid1), button_delete, 0, 15, 3, 1);

// Page 2 : Danh sách vé : --
    tab_label = gtk_label_new("Danh sách vé");
    grid1 = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid1), 20);
    gtk_grid_set_column_spacing(GTK_GRID(grid1), 30);
    gtk_widget_set_halign(grid1, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(grid1, GTK_ALIGN_CENTER);

    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), grid1, tab_label);

    label_NULL = gtk_label_new("          ");
    gtk_widget_set_halign(label_NULL, GTK_ALIGN_CENTER);
    gtk_grid_attach(GTK_GRID(grid1), label_NULL, 0, 0, 30, 1);

    label_NULL = gtk_label_new("Các vé máy bay sẵn có : ");
    gtk_widget_set_halign(label_NULL, GTK_ALIGN_START);
    gtk_grid_attach(GTK_GRID(grid1), label_NULL, 0, 1, 30, 1);

    GtkWidget *list_box1 = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_grid_attach(GTK_GRID(grid1), list_box1, 0, 2, 30, 15);

    GtkWidget *scroll_window1 = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_window1), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_box_pack_start(GTK_BOX(list_box1), scroll_window1, TRUE, TRUE, 0);

    // Tạo danh sách 
    GtkWidget *flight_list1 = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_add(GTK_CONTAINER(scroll_window1), flight_list1);

    ticket *t = (ticket*)malloc(1000*sizeof(ticket));
    bool found = FALSE;
    int i=0;

    FILE *file = fopen("flight.txt","r");
    while(fscanf(file, "%d %s %s %s %s %s %d %lf", &(t+i)->Flight, (t+i)->Airlines, (t+i)->From ,(t+i)->To ,(t+i)->Date ,(t+i)->Time, &(t+i)->Seat, &(t+i)->Price) != EOF)
    {
        DATE d;
        switch_date(t[i].Date, &d);
        switch_time(t[i].Time, &d);
        int check1 = date_compare(d); 
        bool check2 = time_compare(d);

        if( check1 == 0 && check2 == TRUE || check1 == 1 && check2 == TRUE || check1 == 2)
        {
            found = TRUE;

            char flight_button_label[500];
            snprintf(flight_button_label, sizeof(flight_button_label), 
                "Số hiệu : %d -- Hãng : %s -- Bay từ %s đến %s --- Giá vé : %.3lf", 
                (t+i)->Flight, (t+i)->Airlines, (t+i)->From , (t+i)->To , (t+i)->Price);
            
            GtkWidget *flight_button = gtk_button_new_with_label(flight_button_label);
            // g_signal_connect(flight_button, "clicked", G_CALLBACK(on_flight_button_clicked), (t+i));
            gtk_box_pack_start(GTK_BOX(flight_list1), flight_button, FALSE, FALSE, 0);
        }
        i++;
    }
    fclose(file);

    if(!found)
    {
        GtkWidget *label_info = gtk_label_new("Tạm thời không có chuyến bay nào");
        gtk_box_pack_start(GTK_BOX(flight_list1), label_info, TRUE, TRUE, 0);
    }


// Page 3 : Kiểm soát tài khoản : ---
    tab_label = gtk_label_new("Tài khoản khách");
    grid1 = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid1), 20);
    gtk_grid_set_column_spacing(GTK_GRID(grid1), 25);
    gtk_widget_set_halign(grid1, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(grid1, GTK_ALIGN_CENTER);

    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), grid1, tab_label);

    label_NULL = gtk_label_new("          ");
    gtk_widget_set_halign(label_NULL, GTK_ALIGN_CENTER);
    gtk_grid_attach(GTK_GRID(grid1), label_NULL, 0, 0, 25, 1);

    GtkWidget *label_info = gtk_label_new("Các tài khoản đã đăng ký : ");
    gtk_widget_set_halign(label_info, GTK_ALIGN_START);
    gtk_grid_attach(GTK_GRID(grid1), label_info, 0, 1, 10, 1);

    // Tạo danh sách
    GtkWidget *list_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_grid_attach(GTK_GRID(grid1), list_box, 0, 4, 25, 10);

    GtkWidget *scroll_window = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_window), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_box_pack_start(GTK_BOX(list_box), scroll_window, TRUE, TRUE, 0);

    GtkWidget *acc_list = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(scroll_window), acc_list);

    found = FALSE;
    char user[100],password[100],button_account_label[200];
    file = fopen("account.txt","r");
    while(fscanf(file,"%s %s",user,password)!=EOF)
    {
        found = TRUE;

        pair_user *pair = (pair_user*) malloc (sizeof(pair_user));
        pair->first_user = strdup(user);
        pair->second_password = strdup(password);

        snprintf(button_account_label, sizeof(button_account_label), 
            "Tài khoản : %s  ---- Mật khẩu : %s", user, password);
        
        GtkWidget *button_account = gtk_button_new_with_label(button_account_label);
        g_signal_connect(button_account, "clicked", G_CALLBACK(button_account_clicked), pair);
        gtk_box_pack_start(GTK_BOX(acc_list), button_account, FALSE, FALSE, 0);
    }
    fclose(file);

    if(!found)
    {
        label_NULL = gtk_label_new("Không có tài khoản nào được đăng kí");
        gtk_box_pack_start(GTK_BOX(acc_list), label_NULL, TRUE, TRUE, 0);
    }
    
// Page 4 : Báo cáo ( đã thêm bao nhiêu vé, vé hết slot, người dùng vừa mua vé ... )
    tab_label = gtk_label_new("Báo cáo");
    grid1 = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid1), 20);
    gtk_grid_set_column_spacing(GTK_GRID(grid1), 25);
    gtk_widget_set_halign(grid1, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(grid1, GTK_ALIGN_CENTER);

    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), grid1, tab_label);

    // Tạo danh sách báo cáo về người dùng 
    list_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_grid_attach(GTK_GRID(grid1), list_box, 0, 2, 25, 8);

    scroll_window = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_window), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_box_pack_start(GTK_BOX(list_box), scroll_window, TRUE, TRUE, 0);

    GtkWidget *ticket_list_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_add(GTK_CONTAINER(scroll_window), ticket_list_box);

    label_NULL = gtk_label_new("            ");
    gtk_grid_attach(GTK_GRID(grid1), label_NULL, 0, 0, 25, 1);
    label_NULL = gtk_label_new("Các giao dịch được thực hiện (mua vé) : ");
    gtk_widget_set_halign(label_NULL, GTK_ALIGN_START);
    gtk_grid_attach(GTK_GRID(grid1), label_NULL, 0, 1, 25, 1);

    found = FALSE;
    file = fopen("buy_ticket.txt","r");
    char user_name[100],info[500];
    ticket a;
    DATE d;
    while(fscanf(file, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d", &d.DAY, &d.MONTH, &d.YEAR, &d.HOUR, &d.MINUTE, user_name, &a.Flight, a.Airlines, a.From ,a.To ,a.Date ,a.Time, &a.Seat, &a.Price, &a.Status) != EOF)
    {
        if(a.Status)
        {
            found = TRUE;
            snprintf(info, sizeof(info), 
                    "%d/%d/%d -- %d:%d : %s đã mua vé\nChuyến bay số hiệu %d -- số ghế : %d ",
                    d.DAY, d.MONTH, d.YEAR, d.HOUR, d.MINUTE, user_name, a.Flight, a.Seat);

            label_info = gtk_label_new(info);
            GtkWidget *button_info = gtk_button_new_with_label(info);
            gtk_box_pack_start(GTK_BOX(ticket_list_box), button_info, FALSE, TRUE, 1);
        }
    }
    fclose(file);

    if(!found)
    {
        label_NULL = gtk_label_new("Không có giao dịch nào được thực hiện");
        gtk_box_pack_start(GTK_BOX(ticket_list_box), label_NULL, TRUE, TRUE, 0);
    }

    // Tạo danh sách hoàn vé
    label_NULL = gtk_label_new("            ");
    gtk_grid_attach(GTK_GRID(grid1), label_NULL, 0, 11, 25, 1);
    label_NULL = gtk_label_new("Các giao dịch được thực hiện (hoàn vé) : ");
    gtk_widget_set_halign(label_NULL, GTK_ALIGN_START);
    gtk_grid_attach(GTK_GRID(grid1), label_NULL, 0, 12, 25, 1);

    list_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_grid_attach(GTK_GRID(grid1), list_box, 0, 13, 25, 6);

    scroll_window = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_window), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_box_pack_start(GTK_BOX(list_box), scroll_window, TRUE, TRUE, 0);

    ticket_list_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_add(GTK_CONTAINER(scroll_window), ticket_list_box);

    found = FALSE;
    file = fopen("buy_ticket.txt","r");
    while(fscanf(file, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d", &d.DAY, &d.MONTH, &d.YEAR, &d.HOUR, &d.MINUTE, user_name, &a.Flight, a.Airlines, a.From ,a.To ,a.Date ,a.Time, &a.Seat, &a.Price, &a.Status) != EOF)
    {
        if(!a.Status)
        {
            found = TRUE;
            snprintf(info, sizeof(info), 
                    "%d/%d/%d -- %d:%d : %s đã trả vé\nChuyến bay số hiệu %d -- số ghế : %d ",
                    d.DAY, d.MONTH, d.YEAR, d.HOUR, d.MINUTE, user_name, a.Flight, a.Seat);

            // label_info = gtk_label_new(info);
            GtkWidget *button_info = gtk_button_new_with_label(info);
            gtk_box_pack_start(GTK_BOX(ticket_list_box), button_info, FALSE, TRUE, 1);
        }
    }
    fclose(file);

    if(!found)
    {
        label_NULL = gtk_label_new("Không có giao dịch nào được thực hiện");
        gtk_box_pack_start(GTK_BOX(ticket_list_box), label_NULL, TRUE, TRUE, 0);
    }

// Page 5 :
    tab_label = gtk_label_new("Doanh thu/Thống kê");
    grid1 = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid1), 10);
    gtk_grid_set_column_spacing(GTK_GRID(grid1), 25);
    gtk_widget_set_halign(grid1, GTK_ALIGN_CENTER);
    // gtk_widget_set_valign(grid1, GTK_ALIGN_CENTER);

    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), grid1, tab_label);

    // Doanh thu
    label_NULL = gtk_label_new("            ");
    gtk_grid_attach(GTK_GRID(grid1), label_NULL, 0, 0, 25, 1);

    double revenue = 0;

    found = FALSE;
    file = fopen("buy_ticket.txt","r");
    while(fscanf(file, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d", &d.DAY, &d.MONTH, &d.YEAR, &d.HOUR, &d.MINUTE, user_name, &a.Flight, a.Airlines, a.From ,a.To ,a.Date ,a.Time, &a.Seat, &a.Price, &a.Status) != EOF)
    {
        if(a.Status)
            revenue += a.Price;

        else revenue -= a.Price; 
    }
    fclose(file);

    char revenue_today[100];
    snprintf(revenue_today, sizeof(revenue_today), "Doanh thu hôm nay  :  %.3lf", revenue);
    GtkWidget *label_function = gtk_label_new(revenue_today);
    gtk_widget_set_halign(label_function, GTK_ALIGN_START);
    gtk_grid_attach(GTK_GRID(grid1), label_function, 0, 1, 25, 1);
        // ghi vào lịch sử nếu thời gian là 23:59;
    if(today.HOUR == 23 && today.MINUTE == 59)
    {
        file = fopen("revenue_history.txt","a");
        fprintf(file,"%d %d %d %.3lf\n", today.DAY, today.MONTH, today.YEAR, revenue);
        fclose(file);
    }
    // Phân tích, thống kê;
    label_NULL = gtk_label_new("            ");
    gtk_grid_attach(GTK_GRID(grid1), label_NULL, 0, 2, 25, 1);

    label_function = gtk_label_new("Lịch sử doanh thu : ");
    gtk_widget_set_halign(label_function, GTK_ALIGN_START);
    gtk_grid_attach(GTK_GRID(grid1), label_function, 0, 3, 25, 1);
 
    // label_NULL = gtk_label_new("Chức năng này chưa được thiết lập");
    // gtk_grid_attach(GTK_GRID(grid1), label_NULL, 0, 4, 25, 1);
    list_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_grid_attach(GTK_GRID(grid1), list_box, 0, 4, 25, 5);

    scroll_window = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_window), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_box_pack_start(GTK_BOX(list_box), scroll_window, TRUE, TRUE, 0);

    GtkWidget *history_list_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(scroll_window), history_list_box);

    double r;
    char revenue_history[500];
    file = fopen("revenue_history.txt","r");
    while(fscanf(file, "%d %d %d %lf", &d.DAY, &d.MONTH, &d.YEAR, &r) != EOF)
    {
        snprintf(revenue_history, sizeof(revenue_history), 
                    "Doanh thu ngày %d/%d/%d : %.3lf ",
                    d.DAY, d.MONTH, d.YEAR, r);

            GtkWidget *button_info = gtk_button_new_with_label(revenue_history);
            gtk_box_pack_start(GTK_BOX(history_list_box), button_info, FALSE, TRUE, 1);
    }
    fclose(file);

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

    gtk_widget_destroy(win_admin);
    admin_permission("Admin");
}

void add_new_flight_with_file(GtkWidget *widget, gpointer data)
{
    const char *file_flight = gtk_entry_get_text(GTK_ENTRY(data));
    ticket a;

    FILE *file_add = fopen(file_flight,"r");
    if(file_add == NULL)
    {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(win_admin),
                GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                "Không có file đó.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        return;
    }

    FILE *file = fopen("flight.txt","a");
    while(fscanf(file_add, "%s %s %s %s %s %d %lf", a.Airlines, a.From, a.To, a.Date, a.Time, &a.Seat, &a.Price) != EOF)
    {
        a.Flight = flight_num;
        flight_num++;
        fprintf(file, "%d %s %s %s %s %s %d %lf\n", a.Flight, a.Airlines, a.From, a.To, a.Date, a.Time, a.Seat, a.Price);
    }
    fclose(file);
    fclose(file_add);

    GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(win_admin),
                GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                "Đã thêm thành công.");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);

    gtk_widget_destroy(win_admin);
    admin_permission("Admin");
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

void button_account_clicked(GtkWidget *widget, gpointer data)
{
    pair_user *a = (pair_user*) data;
    const char *user = a->first_user;

    char label_info_acc[100];
    snprintf(label_info_acc, sizeof(label_info_acc), "Tài khoản : %s ", user);

// Tạo cửa sổ dialog
    GtkWidget *dialog;
    dialog = gtk_dialog_new_with_buttons(label_info_acc,
                                         NULL,
                                         GTK_DIALOG_MODAL,
                                         "_CLOSE",
                                         GTK_RESPONSE_CLOSE,
                                         NULL);

    gtk_window_set_default_size(GTK_WINDOW(dialog), 800, 600);

    GtkWidget *content_area;
    content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));

    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 20);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 25);
    gtk_widget_set_halign(grid, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(grid, GTK_ALIGN_CENTER);

    gtk_container_add(GTK_CONTAINER(content_area), grid);

    GtkWidget *label_info = gtk_label_new("Các vé đã mua : ");
    gtk_widget_set_halign(label_info, GTK_ALIGN_START);
    gtk_grid_attach(GTK_GRID(grid), label_info, 0, 0, 25, 1);

    GtkWidget *list_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 9);
    gtk_grid_attach(GTK_GRID(grid), list_box, 0, 1, 25, 9);

    GtkWidget *scroll_window = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_window), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_box_pack_start(GTK_BOX(list_box), scroll_window, TRUE, TRUE, 0);

    GtkWidget *ticket_list = gtk_box_new(GTK_ORIENTATION_VERTICAL, 9);
    gtk_container_add(GTK_CONTAINER(scroll_window), ticket_list);

// Gọi tên file
    char file_name[100];
    strcpy(file_name, user);
    strcat(file_name, ".txt");

// Đọc file của người dùng - mua
    FILE *file = fopen(file_name,"r");
    ticket t;
    DATE d;
    bool found = FALSE;
    char ticket_label[200],null[100];
    while(fscanf(file, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d", &d.DAY, &d.MONTH, &d.YEAR, &d.HOUR, &d.MINUTE, null, &t.Flight, t.Airlines, t.From ,t.To ,t.Date ,t.Time, &t.Seat, &t.Price, &t.Status) != EOF)
    {
        if(t.Status)
        {
            found = TRUE;
            snprintf(ticket_label, sizeof(ticket_label), 
                "Số hiệu chuyến bay : %d -- Ngày khởi hành : %s\nBay từ %s đến %s\nSố ghế : %d -- Mua lúc %d/%d/%d - %d:%d", 
                t.Flight ,t.Date, t.From, t.To, t.Seat, d.DAY, d.MONTH, d.YEAR, d.HOUR, d.MINUTE);
    
            GtkWidget *ticket_button = gtk_button_new_with_label(ticket_label);
            gtk_box_pack_start(GTK_BOX(ticket_list), ticket_button, FALSE, FALSE, 1);
        }
    }

    if(!found)
    {
        GtkWidget *label_NULL = gtk_label_new("Tài khoản này chưa mua vé nào");
        gtk_box_pack_start(GTK_BOX(ticket_list), label_NULL, TRUE, TRUE, 0);
    }
    fclose(file);

// Danh sách hoàn vé
    label_info = gtk_label_new("Các vé đã trả : ");
    gtk_widget_set_halign(label_info, GTK_ALIGN_START);
    gtk_grid_attach(GTK_GRID(grid), label_info, 0, 10, 25, 1);

    list_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_grid_attach(GTK_GRID(grid), list_box, 0, 11, 25, 9);

    scroll_window = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_window), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_box_pack_start(GTK_BOX(list_box), scroll_window, TRUE, TRUE, 0);

    ticket_list = gtk_box_new(GTK_ORIENTATION_VERTICAL, 9);
    gtk_container_add(GTK_CONTAINER(scroll_window), ticket_list);

    file = fopen(file_name,"r");
    found = FALSE;
    while(fscanf(file, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d", &d.DAY, &d.MONTH, &d.YEAR, &d.HOUR, &d.MINUTE, null, &t.Flight, t.Airlines, t.From ,t.To ,t.Date ,t.Time, &t.Seat, &t.Price, &t.Status) != EOF)
    {
        if(!t.Status)
        {
            found = TRUE;
            snprintf(ticket_label, sizeof(ticket_label), 
                "Số hiệu chuyến bay : %d -- Ngày khởi hành : %s\nBay từ %s đến %s\nSố ghế : %d -- Trả lúc %d/%d/%d - %d:%d", 
                t.Flight ,t.Date, t.From, t.To, t.Seat, d.DAY, d.MONTH, d.YEAR, d.HOUR, d.MINUTE);
    
            GtkWidget *ticket_button = gtk_button_new_with_label(ticket_label);
            gtk_box_pack_start(GTK_BOX(ticket_list), ticket_button, FALSE, FALSE, 1);
        }
    }

    if(!found)
    {
        GtkWidget *label_NULL = gtk_label_new("Tài khoản này chưa hoàn trả vé nào");
        gtk_box_pack_start(GTK_BOX(ticket_list), label_NULL, TRUE, TRUE, 0);
    }
    fclose(file);

    // chạy dialog
    gtk_widget_show_all(dialog);

    gint response = gtk_dialog_run(GTK_DIALOG(dialog));
    if (response == GTK_RESPONSE_CLOSE)
        gtk_widget_destroy(dialog);
}

// giao diện khách --------------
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

// Tạo note book
    GtkWidget *notebook = gtk_notebook_new();
    gtk_grid_attach(GTK_GRID(grid), notebook, 0, 1, 20, 25);

// Page 1 :
    // Tạo thanh tìm kiếm 
    GtkWidget *tab_label = gtk_label_new("Trang chủ");

    GtkWidget *grid1 = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid1), 25);
    gtk_grid_set_column_spacing(GTK_GRID(grid1), 20);
    gtk_widget_set_halign(grid1, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(grid1, GTK_ALIGN_CENTER);

    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), grid1, tab_label);

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_grid_attach(GTK_GRID(grid1), box, 0, 0, 5, 1);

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
    gtk_grid_attach(GTK_GRID(grid1), list_box, 0, 4, 20, 15);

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
        DATE d;
        switch_date(a[i].Date, &d);
        switch_time(a[i].Time, &d);
        int check1 = date_compare(d); 
        bool check2 = time_compare(d);

        if( check1 == 0 && check2 == TRUE || check1 == 1 && check2 == TRUE || check1 == 2)
        {
            found = TRUE;

            char flight_button_label[500];
            snprintf(flight_button_label, sizeof(flight_button_label), 
                "Số hiệu : %d -- Hãng : %s -- Bay từ %s đến %s --- Giá vé : %.3lf", 
                (a+i)->Flight, (a+i)->Airlines, (a+i)->From , (a+i)->To , (a+i)->Price);
            
            GtkWidget *flight_button = gtk_button_new_with_label(flight_button_label);
            g_signal_connect(flight_button, "clicked", G_CALLBACK(on_flight_button_clicked), (a+i));
            gtk_box_pack_start(GTK_BOX(flight_list), flight_button, FALSE, FALSE, 0);
        }
        i++;
    }
    fclose(file);

    if(!found)
    {
        GtkWidget *label_info = gtk_label_new("Tạm thời không có chuyến bay nào");
        gtk_box_pack_start(GTK_BOX(flight_list), label_info, TRUE, TRUE, 0);
    }

// Page 2 : Các vé đã mua và hoàn trả 
    // Khởi tạo
    tab_label = gtk_label_new("Vé đã mua/trả");

    grid1 = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid1), 20);
    gtk_grid_set_column_spacing(GTK_GRID(grid1), 25);
    gtk_widget_set_halign(grid1, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(grid1, GTK_ALIGN_CENTER);

    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), grid1, tab_label);

    //Tạo danh sách vé và nhấp zô để hoàn trả
        // Gọi tên file
        char file_name[100];
        strcpy(file_name, name);
        strcat(file_name, ".txt");

        // Tạo danh sách vé mua
    GtkWidget *label_NULL = gtk_label_new("            ");
    gtk_grid_attach(GTK_GRID(grid1), label_NULL, 0, 0, 25, 1);
    label_NULL = gtk_label_new("Các vé đã mua : ");
    gtk_widget_set_halign(label_NULL, GTK_ALIGN_START);
    gtk_grid_attach(GTK_GRID(grid1), label_NULL, 0, 1, 25, 1);

    list_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_grid_attach(GTK_GRID(grid1), list_box, 0, 2, 25, 8);

    scroll_window = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_window), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_box_pack_start(GTK_BOX(list_box), scroll_window, TRUE, TRUE, 0);

    GtkWidget *ticket_list = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(scroll_window), ticket_list);

    char name_null[50];
    ticket *b = (ticket*)malloc(1000*sizeof(ticket));
    DATE *d = (DATE*)malloc(1000*sizeof(DATE));
    found = FALSE;
    i=0;

    file = fopen(file_name,"r");
    while(fscanf(file, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d", &(d+i)->DAY, &(d+i)->MONTH, &(d+i)->YEAR, &(d+i)->HOUR, &(d+i)->MINUTE, name_null, &(b+i)->Flight, (b+i)->Airlines, (b+i)->From ,(b+i)->To ,(b+i)->Date ,(b+i)->Time, &(b+i)->Seat, &(b+i)->Price, &(b+i)->Status) != EOF)
    {
        if((b+i)->Status)
        {
            found = TRUE;

            char flight_button_label[500];
            snprintf(flight_button_label, sizeof(flight_button_label), 
                "%d/%d/%d -- %d:%d\nSố hiệu : %d -- Hãng : %s -- Bay từ %s đến %s\nSố ghế : %d --- Giá vé : %.3lf", 
                (d+i)->DAY, (d+i)->MONTH, (d+i)->YEAR, (d+i)->HOUR, (d+i)->MINUTE, (b+i)->Flight, (b+i)->Airlines, (b+i)->From , (b+i)->To , (b+i)->Seat, (b+i)->Price);

            Combined *data = (Combined *)malloc(sizeof(Combined));
            data->first_date = &d[i];
            data->second_ticket = &b[i];

            GtkWidget *ticket_button = gtk_button_new_with_label(flight_button_label);
            g_signal_connect(ticket_button, "clicked", G_CALLBACK(ticket_refund), data);
            gtk_box_pack_start(GTK_BOX(ticket_list), ticket_button, FALSE, FALSE, 0);
            i++;
        }
    }
    fclose(file);

    if(!found)
    {
        GtkWidget *label_info = gtk_label_new("Quý khách chưa mua vé nào");
        gtk_box_pack_start(GTK_BOX(ticket_list), label_info, TRUE, TRUE, 0);
    }

        // Danh sách vé trả
    label_NULL = gtk_label_new("            ");
    gtk_grid_attach(GTK_GRID(grid1), label_NULL, 0, 10, 25, 1);
    label_NULL = gtk_label_new("Các vé đã trả : ");
    gtk_widget_set_halign(label_NULL, GTK_ALIGN_START);
    gtk_grid_attach(GTK_GRID(grid1), label_NULL, 0, 11, 25, 1);

    list_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_grid_attach(GTK_GRID(grid1), list_box, 0, 12, 25, 8);

    scroll_window = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_window), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_box_pack_start(GTK_BOX(list_box), scroll_window, TRUE, TRUE, 0);

    ticket_list = gtk_box_new(GTK_ORIENTATION_VERTICAL, 7);
    gtk_container_add(GTK_CONTAINER(scroll_window), ticket_list);

    b = (ticket*)malloc(1000*sizeof(ticket));
    d = (DATE*)malloc(1000*sizeof(DATE));
    found = FALSE;
    i=0;

    file = fopen(file_name,"r");
    while(fscanf(file, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d", &(d+i)->DAY, &(d+i)->MONTH, &(d+i)->YEAR, &(d+i)->HOUR, &(d+i)->MINUTE, name_null, &(b+i)->Flight, (b+i)->Airlines, (b+i)->From ,(b+i)->To ,(b+i)->Date ,(b+i)->Time, &(b+i)->Seat, &(b+i)->Price, &(b+i)->Status) != EOF)
    {
        if(!((b+i)->Status))
        {
            found = TRUE;

            char flight_button_label[500];
            snprintf(flight_button_label, sizeof(flight_button_label), 
                "%d/%d/%d -- %d:%d\nSố hiệu : %d -- Hãng : %s -- Bay từ %s đến %s\nSố ghế : %d --- Giá vé : %.3lf", 
                (d+i)->DAY, (d+i)->MONTH, (d+i)->YEAR, (d+i)->HOUR, (d+i)->MINUTE, (b+i)->Flight, (b+i)->Airlines, (b+i)->From , (b+i)->To , (b+i)->Seat, (b+i)->Price);
            
            GtkWidget *ticket_button = gtk_button_new_with_label(flight_button_label);
            gtk_box_pack_start(GTK_BOX(ticket_list), ticket_button, FALSE, FALSE, 0);
            i++;
        }
    }
    fclose(file);

    if(!found)
    {
        GtkWidget *label_info = gtk_label_new("Quý khách chưa hoàn trả vé nào");
        gtk_box_pack_start(GTK_BOX(ticket_list), label_info, TRUE, TRUE, 0);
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

    if(strlen(flight_from) == 0 || strlen(flight_to) == 0)
    {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(win_guess),
                GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
                "Hãy điền đủ điểm đến và điểm đi.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        
        return;
    }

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
    if(strlen(flight_date) != 0)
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

    else
        while(fscanf(file, "%d %s %s %s %s %s %d %lf", &(a+i)->Flight, (a+i)->Airlines, (a+i)->From ,(a+i)->To ,(a+i)->Date ,(a+i)->Time, &(a+i)->Seat, &(a+i)->Price) != EOF)
        {
            if(strcmp(flight_from,(a+i)->From) == 0 && strcmp(flight_to,(a+i)->To) == 0)
            {
                found = TRUE;
                // Tạo danh sách chuyến bay 0 1 
                char flight_button_label[500];
                snprintf(flight_button_label, sizeof(flight_button_label), 
                    "Số hiệu : %d -- Hãng : %s -- Ngày khởi hành : %s --- Giá vé : %.3lf", 
                    (a+i)->Flight, (a+i)->Airlines, (a+i)->Date, (a+i)->Price);
                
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
    win_flight_info = gtk_window_new(GTK_WINDOW_TOPLEVEL);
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
    gtk_grid_attach(GTK_GRID(grid), list_box, 0, 6, 6, 20);

    GtkWidget *scroll_window = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_window), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_box_pack_start(GTK_BOX(list_box), scroll_window, TRUE, TRUE, 0);

    // Tạo các nút về số ghế 
    GtkWidget *seat_list = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 15);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 20);
    gtk_container_add(GTK_CONTAINER(scroll_window), seat_list);

    int n = a->Seat+1;
    ticket *b = (ticket*) malloc (n*sizeof(ticket));
    for(int i=1;i<n;++i)
    {
        b[i] = *a;
        b[i].Seat = i;
    }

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
            g_signal_connect(seat_button, "clicked", G_CALLBACK(seat_button_clicked), (b+j));
        }
    }

    gtk_widget_show_all(win_flight_info);
}

void destroy_win_flight_info(GtkWidget *widget, gpointer data)
{
    gtk_widget_destroy(GTK_WIDGET(data));
    //reload 
    gtk_widget_destroy(win_guess);
    guess_permission(user_login_name);
}

void seat_button_clicked(GtkWidget *widget, gpointer data)
{
    ticket *x = (ticket*) data;
    int day = today.DAY;
    int month = today.MONTH;
    int year = today.YEAR;
    int hour = today.HOUR;
    int minute = today.MINUTE;

    char file_name[100];
    strcpy(file_name, user_login_name);
    strcat(file_name, ".txt");

    bool found = FALSE;
    char name_null[50];
    ticket a;
    DATE d;

    // while(fscanf(file, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d", &d.DAY, &d.MONTH, &d.YEAR, &d.HOUR, &d.MINUTE, name_null, &a.Flight, a.Airlines, a.From ,a.To ,a.Date ,a.Time, &a.Seat, &a.Price, &a.Status) != EOF)

    FILE *file = fopen("buy_ticket.txt", "r");
    while(fscanf(file, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d", &d.DAY, &d.MONTH, &d.YEAR, &d.HOUR, &d.MINUTE, name_null, &a.Flight, a.Airlines, a.From ,a.To ,a.Date ,a.Time, &a.Seat, &a.Price, &a.Status) != EOF)
    {
        if(x->Flight == a.Flight && a.Seat == x->Seat)
        {
            if(a.Status == 1)
                found = TRUE;
            else
                found = FALSE;
        }
    }
    fclose(file);

    if(!found)
    {
    // Tạo cửa sổ dialog để thanh toán
        GtkWidget *dialog;
        dialog = gtk_dialog_new_with_buttons("Thanh toán",
                                         NULL,
                                         GTK_DIALOG_MODAL,
                                         "_OK",
                                         GTK_RESPONSE_OK,
                                         "_Cancel",
                                         GTK_RESPONSE_CANCEL,
                                         NULL);

        gtk_window_set_default_size(GTK_WINDOW(dialog), 300, 200);                                

        GtkWidget *content_area;
        content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));

        GtkWidget *grid = gtk_grid_new();
        gtk_grid_set_row_spacing(GTK_GRID(grid), 10);
        gtk_grid_set_column_spacing(GTK_GRID(grid), 15);
        gtk_widget_set_halign(grid, GTK_ALIGN_CENTER);
        gtk_widget_set_valign(grid, GTK_ALIGN_CENTER);

        gtk_container_add(GTK_CONTAINER(content_area), grid);

        GtkWidget *instructions_notice = gtk_label_new("Ok - Đồng ý thanh toán");
        // gtk_widget_set_halign(instructions_notice, GTK_ALIGN_START);
        gtk_grid_attach(GTK_GRID(grid), instructions_notice, 0, 0, 5, 1);

        instructions_notice = gtk_label_new("Cancel - Hủy thanh toán");
        // gtk_widget_set_halign(instructions_notice, GTK_ALIGN_START);
        gtk_grid_attach(GTK_GRID(grid), instructions_notice, 0, 1, 5, 1);

    // Hiển thị cửa sổ ---
        gtk_widget_show_all(dialog);
        
        gint response = gtk_dialog_run(GTK_DIALOG(dialog));
        if (response == GTK_RESPONSE_CANCEL)
            gtk_widget_destroy(dialog);

        else
        {
            x->Status = 1;
            FILE *file = fopen(file_name, "a");
            fprintf(file, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d\n", day, month, year, hour, minute, user_login_name, x->Flight, x->Airlines, x->From ,x->To ,x->Date ,x->Time, x->Seat, x->Price, x->Status);
            fclose(file);

            FILE *file_buy = fopen("buy_ticket.txt", "a");
            fprintf(file_buy, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d\n", day, month, year, hour, minute, user_login_name, x->Flight, x->Airlines, x->From ,x->To ,x->Date ,x->Time, x->Seat, x->Price, x->Status);
            fclose(file_buy);
            gtk_widget_destroy(dialog);

            GtkWidget *dialog1 = gtk_message_dialog_new(GTK_WINDOW(win_flight_info),
                    GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_CLOSE,
                    "Đã mua vé thành công");
            gtk_dialog_run(GTK_DIALOG(dialog1));
            gtk_widget_destroy(dialog1);
        }
        return;
    }

    GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(win_flight_info),
                GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_CLOSE,
                "Vé đó đã bị mua");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
}

void ticket_refund(GtkWidget *widget, gpointer data)
{
    Combined *c = (Combined*)data;
    ticket *x = c->second_ticket;
    DATE y;
    switch_date(x[0].Date, &y);

    ticket a;
    DATE d;
    int day = today.DAY;
    int month = today.MONTH;
    int year = today.YEAR;
    int hour = today.HOUR;
    int minute = today.MINUTE;

    if(date_compare(y) == 2)
    {
        // tạo cửa sổ xác nhận
        GtkWidget *dialog1;
        dialog1 = gtk_dialog_new_with_buttons("Hoàn trả vé",
                                         NULL,
                                         GTK_DIALOG_MODAL,
                                         "_OK",
                                         GTK_RESPONSE_OK,
                                         "_Cancel",
                                         GTK_RESPONSE_CANCEL,
                                         NULL);

        gtk_window_set_default_size(GTK_WINDOW(dialog1), 300, 200);                                

        GtkWidget *content_area;
        content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog1));

        GtkWidget *grid = gtk_grid_new();
        gtk_grid_set_row_spacing(GTK_GRID(grid), 10);
        gtk_grid_set_column_spacing(GTK_GRID(grid), 15);
        gtk_widget_set_halign(grid, GTK_ALIGN_CENTER);
        gtk_widget_set_valign(grid, GTK_ALIGN_CENTER);

        gtk_container_add(GTK_CONTAINER(content_area), grid);

        GtkWidget *instructions_notice = gtk_label_new("Ok - Đồng ý hoàn vé");
        // gtk_widget_set_halign(instructions_notice, GTK_ALIGN_START);
        gtk_grid_attach(GTK_GRID(grid), instructions_notice, 0, 0, 5, 1);

        instructions_notice = gtk_label_new("Cancel - Hủy hoàn/trả vé");
        // gtk_widget_set_halign(instructions_notice, GTK_ALIGN_START);
        gtk_grid_attach(GTK_GRID(grid), instructions_notice, 0, 1, 5, 1);

    // Hiển thị cửa sổ ---
        gtk_widget_show_all(dialog1);

        gint response = gtk_dialog_run(GTK_DIALOG(dialog1));
        if(response == GTK_RESPONSE_CANCEL)
            gtk_widget_destroy(dialog1);
        
        else
        {
            char file_name[100],user_name[100];
            strcpy(file_name, user_login_name);
            strcat(file_name, ".txt");

            FILE *temp_file = fopen("temp.txt","w");
            FILE *file = fopen(file_name,"r");

            while(fscanf(file, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d", &d.DAY, &d.MONTH, &d.YEAR, &d.HOUR, &d.MINUTE, user_name, &a.Flight, a.Airlines, a.From ,a.To ,a.Date ,a.Time, &a.Seat, &a.Price, &a.Status) != EOF)
            {
                if(x->Flight == a.Flight && a.Seat == x->Seat)
                {
                    int status = 0;
                    fprintf(temp_file, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d\n", day, month, year, hour, minute, user_login_name, x->Flight, x->Airlines, x->From ,x->To ,x->Date ,x->Time, x->Seat, x->Price, status);
                }
                else
                    fprintf(temp_file, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d\n", d.DAY, d.MONTH, d.YEAR, d.HOUR, d.MINUTE, user_login_name, a.Flight, a.Airlines, a.From ,a.To ,a.Date ,a.Time, a.Seat, a.Price, a.Status);
            }

            fclose(file);
            fclose(temp_file);

            remove(file_name);
            rename("temp.txt", file_name);

            int status=0;
            FILE *file_buy = fopen("buy_ticket.txt", "a");
            fprintf(file_buy, "%d %d %d %d %d %s %d %s %s %s %s %s %d %lf %d\n", day, month, year, hour, minute, user_login_name, x->Flight, x->Airlines, x->From ,x->To ,x->Date ,x->Time, x->Seat, x->Price, status);
            fclose(file_buy);
            gtk_widget_destroy(dialog1);

            GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(win_flight_info),
                        GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_CLOSE,
                        "Đã hoàn vé.");
                gtk_dialog_run(GTK_DIALOG(dialog));
                gtk_widget_destroy(dialog);

            // reload lại trang
            gtk_widget_destroy(win_guess);
            guess_permission(user_login_name);
        }
    }
    else
    {
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(win_flight_info),
                    GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_CLOSE,
                    "Không thể hoàn vé do quá thời gian quy định.");
            gtk_dialog_run(GTK_DIALOG(dialog));
            gtk_widget_destroy(dialog);
    }
}


