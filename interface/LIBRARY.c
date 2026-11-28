#include <gtk/gtk.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>


#define MAX_LINE_LENGTH 100

typedef struct BOOK{
    int bookID;
    char bookTITLE[20];
    char authorNAME[20];
    bool availSTATUS;
 } BOOK;
 typedef struct USER{
    int userID;
    char name[50];
    int requestBOOKID;
 } USER;
 FILE *bookinventory;

typedef struct node
{
    BOOK data;
    struct node *next;
} node;
typedef struct stack
{
    node *top;
} stack;

void *InitStack(stack *s)
{
    if (s != NULL)
    {
        s->top = NULL;
    }
    return s;
}
void Push(BOOK newbook, stack *s)
{
    node *newNode = (node *)malloc(sizeof(node));
    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    newNode->data = newbook;
    newNode->next = s->top;
    s->top = newNode;
}

void Pop(stack *s, BOOK book)
{
    if (s->top == NULL)
    {
        printf("There are no books available in this section");
    }
    else
    {
        node *temp=s->top;
        book = (s->top)->data;
        s->top = s->top->next;
        free(temp);
    }
}
bool IsSEmpty(stack *s)
{
    if (s->top == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}
void Top(stack *s)
{
    if (s->top == NULL)
    {
        printf("The stack is empty.\n");
        return;
    }

    printf("Book ID: %d\n", (s->top)->data.bookID);
    printf("Book title: %s\n", (s->top)->data.bookTITLE);
    printf("Author name: %s\n", (s->top)->data.authorNAME);
    printf("Available: %s\n", (s->top)->data.availSTATUS ? "Yes" : "No");
}
void DisplayStack(stack *s, GtkWidget *result_label)
{
    if (s == NULL || s->top == NULL)
    {
        gtk_label_set_text(GTK_LABEL(result_label), "The stack is empty.");
        return;
    }

    node *current = s->top;
    gchar *result_text = g_strdup("Books in the stack:\n");

    while (current != NULL)
    {
        // Assuming BOOK has a field `title` of type `char*`
        gchar *book_info = g_strdup_printf("\nBook ID: %d\nBook Title: %s\nAuthor Name: %s\nAvailability: %s\n",
                                          current->data.bookID, current->data.bookTITLE, current->data.authorNAME,
                                          current->data.availSTATUS ? "Yes" : "No");
        result_text = g_strjoin("", result_text, book_info, NULL);
        g_free(book_info);
        current = current->next;
    }

    gtk_label_set_text(GTK_LABEL(result_label), result_text);
    g_free(result_text);
}

void saveStack(stack* s) 
{ FILE *filestack = fopen("stack.txt", "w");

 node* current; 
 BOOK book;
 current = s->top;
 while (current) { 
    fprintf(filestack, "%d %s %s %d\n", current->data.bookID, current->data.bookTITLE, current->data.authorNAME, 1);
     current = current->next; }}

 void loadStack(stack* s)
  { FILE *filestack = fopen("stack.txt", "r");
   if (!filestack) return;
    BOOK book;
    char line[100];
     while (fgets(line,sizeof(line),filestack))
        {sscanf(line, "%d %s %s %d", &book.bookID, book.bookTITLE, book.authorNAME, (int*)&book.availSTATUS) ;
       Push(book,s); } 
      fclose(filestack); }  
      typedef struct Queuenode
{
    USER data;              // user data
    struct Queuenode *next; // Pointer to the next node
} QueueNode;

// Queue structure
typedef struct
{
    QueueNode *head; // Pointer to the front of the queue
    QueueNode *tail; // Pointer to the rear of the queue
} Queue;

void InitQueue(Queue *Q)
{
    Q->head = NULL;
    Q->tail = NULL;
}

void Enqueue(Queue *Q, USER newuser)
{
    if (!Q)
    {
        printf("Queue is NULL.\n");
        return;
    }

    QueueNode *newNode = (QueueNode *)malloc(sizeof(QueueNode));
    if (!newNode)
    {
        printf("Memory error.\n");
        return;
    }

    newNode->data = newuser;
    newNode->next = NULL;

    if (Q->tail)
    {
        Q->tail->next = newNode; // Append to the end of the queue
    }
    else
    {
        Q->head = newNode; // If queue was empty, update head
    }
    Q->tail = newNode;
}

bool Dequeue(Queue *Q, USER user)
{
    if (!Q->head)
    {
        printf("Queue is empty. Cannot dequeue.\n");
        return false;
    }

    QueueNode *temp = Q->head;
    user = temp->data;      // Retrieve the book data
    Q->head = Q->head->next; // Move the front to the next node

    if (!Q->head)
    {
        Q->tail = NULL; // If queue is now empty, reset rear
    }

    free(temp);
    return true;
}

// Checks if the queue is empty by verifying if the head pointer is NULL.
bool IsQEmpty(Queue *Q)
{
    if (Q == NULL)
    {
        return true; // or handle the error as appropriate
    }
    return Q->head == NULL;
}

/* Function to view the user at the front of the queue.
It checks if the queue is valid and not empty, then prints the book details.
If valid, it prints the details of the book at the front.*/
void Front(Queue *Q)
{
    if (!Q)
    {
        printf("Queue pointer is null.\n");
        return;
    }
    if (!Q->head)
    {
        printf("Queue is empty.\n");
        return;
    }
    USER user = Q->head->data;
    printf("\nUser ID: %d, Name: %s, Requested Book ID: %d\n",
           user.userID, user.name, user.requestBOOKID);
}

void DisplayQueue(Queue *Q, GtkWidget *result_label)
{
    if (!Q)
    {
        gtk_label_set_text(GTK_LABEL(result_label), "Invalid queue.");
        return;
    }

    QueueNode *current = Q->head;
    if (!current)
    {
        gtk_label_set_text(GTK_LABEL(result_label), "The queue is empty.");
        return;
    }

    gchar *result_text = g_strdup("Borrow Request Queue:\n");

    while (current)
    {
        USER user = current->data;
        gchar *user_info = g_strdup_printf("\nUser ID: %d, Name: %.49s, Requested Book ID: %d\n", 
                                          user.userID, user.name, user.requestBOOKID);
        result_text = g_strjoin("", result_text, user_info, NULL);
        g_free(user_info);
        current = current->next;
    }

    gtk_label_set_text(GTK_LABEL(result_label), result_text);
    g_free(result_text);
}

void saveQueue(Queue *q) {
     FILE *filequeue = fopen("queue.txt", "w");
    
      QueueNode *current;
      current = q->head; 
      while (current) {
         fprintf(filequeue, "%d %s %d\n", current->data.userID, current->data.name,current->data.requestBOOKID) ;
          current = current->next; } 
         fclose(filequeue); }

         void loadQueue(Queue* q) {
            
             FILE *filequeue = fopen("queue.txt", "r");
              if (!filequeue) return;
               USER user;
                BOOK book;
                char line[100];
                 while (fgets(line,sizeof(line),filequeue))
                    {sscanf(line, "%d %s %d", &user.userID,user.name,&user.requestBOOKID) ;
                        Enqueue(q, user); } fclose(filequeue);}

void loadQueue(Queue *q);
void loadStack(stack *s);


// Declare the stack and queue globally
stack returnStack;
Queue borrowQueue;

// Function declarations
void add_book(GtkWidget *widget, gpointer data);
void borrow_book(GtkWidget *widget, gpointer data);
void return_book(GtkWidget *widget, gpointer data);
void search_book(GtkWidget *widget, gpointer data);
void process_borrow_requests(GtkWidget *widget, gpointer data);
void ProcessBorrowRequests(stack *s, Queue *q, GtkWidget *label);
void switch_operation(GtkWidget *widget, gpointer data);
void display_borrow_queue(GtkWidget *widget, gpointer data);
void display_recently_returned(GtkWidget *widget, gpointer data);

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);



    // Initialize the return stack and the borrow queue
    InitQueue(&borrowQueue);
    InitStack(&returnStack);
    loadQueue(&borrowQueue);
    loadStack(&returnStack);

    // Create the GTK window
    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Library Management");
    gtk_window_set_default_size(GTK_WINDOW(window), 400, 300);

    // Create a vertical box to hold the widgets
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(window), vbox);

    // Create a combo box for operation selection
    GtkWidget *combo_box = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_box), "Add Book");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_box), "Borrow Book");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_box), "Return Book");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_box), "Search Book");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_box), "Process Borrow Request");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_box), "Display Borrow Queue");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_box), "Display Recently Returned Stack");
    gtk_box_pack_start(GTK_BOX(vbox), combo_box, TRUE, TRUE, 0);

    // Containers for each operation form
    GtkWidget *add_book_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    GtkWidget *borrow_book_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    GtkWidget *return_book_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    GtkWidget *search_book_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    GtkWidget *process_request_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    GtkWidget *display_borrow_queue_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    GtkWidget *display_return_stack_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);

    // Add book form
   // Add book form with labels for user prompts
GtkWidget *add_book_label = gtk_label_new("Add a new book");
GtkWidget *book_id_label = gtk_label_new("Book ID: ");
GtkWidget *title_label = gtk_label_new("Title: ");
GtkWidget *author_label = gtk_label_new("Author: ");

GtkWidget *book_id_entry = gtk_entry_new();
GtkWidget *title_entry = gtk_entry_new();
GtkWidget *author_entry = gtk_entry_new();
GtkWidget *add_book_button = gtk_button_new_with_label("Add Book");

// Set the title and author entry widgets as user data for book_id_entry
g_object_set_data(G_OBJECT(book_id_entry), "title_entry", title_entry);
g_object_set_data(G_OBJECT(book_id_entry), "author_entry", author_entry);

// Connect the button signal to the callback function
g_signal_connect(add_book_button, "clicked", G_CALLBACK(add_book), book_id_entry);

// Packing the widgets into the container (use a box container to organize them)
gtk_box_pack_start(GTK_BOX(add_book_container), add_book_label, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(add_book_container), book_id_label, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(add_book_container), book_id_entry, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(add_book_container), title_label, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(add_book_container), title_entry, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(add_book_container), author_label, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(add_book_container), author_entry, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(add_book_container), add_book_button, TRUE, TRUE, 0);
 // Borrow book form
GtkWidget *borrow_book_label = gtk_label_new("Borrow a book");
GtkWidget *user_id_label = gtk_label_new("User ID:");
GtkWidget *username_label = gtk_label_new("Username:");
GtkWidget *requested_book_id_label = gtk_label_new("Requested Book ID:");
GtkWidget *user_id_entry = gtk_entry_new();
GtkWidget *username_entry = gtk_entry_new();
GtkWidget *requested_book_id_entry = gtk_entry_new();
GtkWidget *borrow_book_button = gtk_button_new_with_label("Borrow Book");
GtkWidget *borrow_result_label = gtk_label_new("Result will appear here.");

// Bundle widgets for signal connection
GtkWidget *borrow_widgets[] = {user_id_entry, username_entry, requested_book_id_entry, borrow_result_label};

// Set up signal connection with bundled widgets
g_signal_connect(borrow_book_button, "clicked", G_CALLBACK(borrow_book), borrow_widgets);

// Pack widgets into the container
gtk_box_pack_start(GTK_BOX(borrow_book_container), borrow_book_label, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(borrow_book_container), user_id_label, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(borrow_book_container), user_id_entry, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(borrow_book_container), username_label, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(borrow_book_container), username_entry, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(borrow_book_container), requested_book_id_label, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(borrow_book_container), requested_book_id_entry, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(borrow_book_container), borrow_book_button, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(borrow_book_container), borrow_result_label, TRUE, TRUE, 0);

   // Return book form
GtkWidget *return_book_label = gtk_label_new("Return a book");
GtkWidget *return_book_id_label = gtk_label_new("Enter Book ID to Return:");
GtkWidget *return_book_id_entry = gtk_entry_new();
GtkWidget *return_book_button = gtk_button_new_with_label("Return Book");
GtkWidget *return_result_label = gtk_label_new("Result will appear here.");

// Pack widgets into the container
gtk_box_pack_start(GTK_BOX(return_book_container), return_book_label, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(return_book_container), return_book_id_label, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(return_book_container), return_book_id_entry, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(return_book_container), return_book_button, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(return_book_container), return_result_label, TRUE, TRUE, 0);

// Connect the return_book function to the button click event
g_signal_connect(return_book_button, "clicked", G_CALLBACK(return_book), return_book_id_entry);


    // Search book form
GtkWidget *search_book_label = gtk_label_new("Search for a book:");
GtkWidget *search_book_entry = gtk_entry_new();
GtkWidget *search_book_button = gtk_button_new_with_label("Search Book");
GtkWidget *search_result_label = gtk_label_new("Search result will appear here.");

// Bundle the input and result widgets
GtkWidget *widgets[] = {search_book_entry, search_result_label};

// Set up signal connection with bundled widgets
g_signal_connect(search_book_button, "clicked", G_CALLBACK(search_book), widgets);

// Pack widgets into the container
gtk_box_pack_start(GTK_BOX(search_book_container), search_book_label, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(search_book_container), search_book_entry, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(search_book_container), search_book_button, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(search_book_container), search_result_label, TRUE, TRUE, 0);

    // Process borrow request form setup in GTK
GtkWidget *process_request_label = gtk_label_new("Process Borrow Requests");
GtkWidget *process_request_button = gtk_button_new_with_label("Process Requests");
GtkWidget *status_label = gtk_label_new("");  // Label to show processing status

// Pack the components into the container
gtk_box_pack_start(GTK_BOX(process_request_container), process_request_label, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(process_request_container), process_request_button, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(process_request_container), status_label, TRUE, TRUE, 0);

// Connect the process button to the process_borrow_requests function
g_signal_connect(process_request_button, "clicked", G_CALLBACK(process_borrow_requests), status_label);

    // Display borrow queue container
GtkWidget *display_borrow_queue_button = gtk_button_new_with_label("Display Borrow Queue");
GtkWidget *borrow_queue_result_label = gtk_label_new("Results will appear here.");
g_object_set_data(G_OBJECT(display_borrow_queue_button), "borrow_queue_result_label", borrow_queue_result_label);

g_signal_connect(display_borrow_queue_button, "clicked", G_CALLBACK(display_borrow_queue), NULL);
gtk_box_pack_start(GTK_BOX(display_borrow_queue_container), display_borrow_queue_button, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(display_borrow_queue_container), borrow_queue_result_label, TRUE, TRUE, 0);

    // Display recently returned stack container
GtkWidget *display_return_stack_button = gtk_button_new_with_label("Display Recently Returned Stack");
GtkWidget *recently_returned_result_label = gtk_label_new("Results will appear here.");
g_object_set_data(G_OBJECT(display_return_stack_button), "recently_returned_result_label", recently_returned_result_label);

g_signal_connect(display_return_stack_button, "clicked", G_CALLBACK(display_recently_returned), NULL);
gtk_box_pack_start(GTK_BOX(display_return_stack_container), display_return_stack_button, TRUE, TRUE, 0);
gtk_box_pack_start(GTK_BOX(display_return_stack_container), recently_returned_result_label, TRUE, TRUE, 0);


    // Add operation containers to the main box but keep them hidden initially
    gtk_box_pack_start(GTK_BOX(vbox), add_book_container, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), borrow_book_container, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), return_book_container, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), search_book_container, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), process_request_container, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), display_borrow_queue_container, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), display_return_stack_container, TRUE, TRUE, 0);

    gtk_widget_hide(borrow_book_container);
    gtk_widget_hide(return_book_container);
    gtk_widget_hide(search_book_container);
    gtk_widget_hide(process_request_container);
    gtk_widget_hide(display_borrow_queue_container);
    gtk_widget_hide(display_return_stack_container);

    // Connect the switch_operation callback to combo box
    g_signal_connect(combo_box, "changed", G_CALLBACK(switch_operation), combo_box);

    // Store the containers in the combo box for easy access in the callback
    g_object_set_data(G_OBJECT(combo_box), "add_book_container", add_book_container);
    g_object_set_data(G_OBJECT(combo_box), "borrow_book_container", borrow_book_container);
    g_object_set_data(G_OBJECT(combo_box), "return_book_container", return_book_container);
    g_object_set_data(G_OBJECT(combo_box), "search_book_container", search_book_container);
    g_object_set_data(G_OBJECT(combo_box), "process_request_container", process_request_container);
    g_object_set_data(G_OBJECT(combo_box), "display_borrow_queue_container", display_borrow_queue_container);
    g_object_set_data(G_OBJECT(combo_box), "display_return_stack_container", display_return_stack_container);

    // Show all widgets in the window
    gtk_widget_show_all(window);

    // Connect the "destroy" signal to exit GTK
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    // Start the GTK main loop
    gtk_main();
    saveQueue(&borrowQueue);saveStack(&returnStack);

    return 0;
}

void switch_operation(GtkWidget *widget, gpointer data) {
    GtkComboBox *combo_box = GTK_COMBO_BOX(data);
    int active = gtk_combo_box_get_active(combo_box);

    // Get containers for each operation
    GtkWidget *add_book_container = GTK_WIDGET(g_object_get_data(G_OBJECT(combo_box), "add_book_container"));
    GtkWidget *borrow_book_container = GTK_WIDGET(g_object_get_data(G_OBJECT(combo_box), "borrow_book_container"));
    GtkWidget *return_book_container = GTK_WIDGET(g_object_get_data(G_OBJECT(combo_box), "return_book_container"));
    GtkWidget *search_book_container = GTK_WIDGET(g_object_get_data(G_OBJECT(combo_box), "search_book_container"));
    GtkWidget *process_request_container = GTK_WIDGET(g_object_get_data(G_OBJECT(combo_box), "process_request_container"));
    GtkWidget *display_borrow_queue_container = GTK_WIDGET(g_object_get_data(G_OBJECT(combo_box), "display_borrow_queue_container"));
    GtkWidget *display_return_stack_container = GTK_WIDGET(g_object_get_data(G_OBJECT(combo_box), "display_return_stack_container"));

    // Show the correct container based on the user's choice
    if (active == 0) {
        gtk_widget_show_all(add_book_container);
        gtk_widget_hide(borrow_book_container);
        gtk_widget_hide(return_book_container);
        gtk_widget_hide(search_book_container);
        gtk_widget_hide(process_request_container);
        gtk_widget_hide(display_borrow_queue_container);
        gtk_widget_hide(display_return_stack_container);
    } else if (active == 1) {
        gtk_widget_show_all(borrow_book_container);
        gtk_widget_hide(add_book_container);
        gtk_widget_hide(return_book_container);
        gtk_widget_hide(search_book_container);
        gtk_widget_hide(process_request_container);
        gtk_widget_hide(display_borrow_queue_container);
        gtk_widget_hide(display_return_stack_container);
    } else if (active == 2) {
        gtk_widget_show_all(return_book_container);
        gtk_widget_hide(add_book_container);
        gtk_widget_hide(borrow_book_container);
        gtk_widget_hide(search_book_container);
        gtk_widget_hide(process_request_container);
        gtk_widget_hide(display_borrow_queue_container);
        gtk_widget_hide(display_return_stack_container);
    } else if (active == 3) {
        gtk_widget_show_all(search_book_container);
        gtk_widget_hide(add_book_container);
        gtk_widget_hide(borrow_book_container);
        gtk_widget_hide(return_book_container);
        gtk_widget_hide(process_request_container);
        gtk_widget_hide(display_borrow_queue_container);
        gtk_widget_hide(display_return_stack_container);
    } else if (active == 4) {
        gtk_widget_show_all(process_request_container);
        gtk_widget_hide(add_book_container);
        gtk_widget_hide(borrow_book_container);
        gtk_widget_hide(return_book_container);
        gtk_widget_hide(search_book_container);
        gtk_widget_hide(display_borrow_queue_container);
        gtk_widget_hide(display_return_stack_container);
    } else if (active == 5) {
        gtk_widget_hide(add_book_container);
        gtk_widget_hide(borrow_book_container);
        gtk_widget_hide(return_book_container);
        gtk_widget_hide(search_book_container);
        gtk_widget_hide(process_request_container);
        gtk_widget_show_all(display_borrow_queue_container);
        gtk_widget_hide(display_return_stack_container);
    } else if (active == 6) {
        gtk_widget_hide(add_book_container);
        gtk_widget_hide(borrow_book_container);
        gtk_widget_hide(return_book_container);
        gtk_widget_hide(search_book_container);
        gtk_widget_hide(process_request_container);
        gtk_widget_hide(display_borrow_queue_container);
        gtk_widget_show_all(display_return_stack_container);
    }
}

// The new functions for Display Queue and Stack:
void display_borrow_queue(GtkWidget *widget, gpointer data)
{
    // Create a new window for the borrow queue
    GtkWidget *queue_window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(queue_window), "Borrow Queue");
    gtk_window_set_default_size(GTK_WINDOW(queue_window), 400, 300);  // Set the size of the new window

    // Create a scrolled window for the queue display
    GtkWidget *scrolled_window = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled_window), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);

    // Create a text view to show the results
    GtkWidget *text_view = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(text_view), FALSE);  // Make the text view non-editable
    gtk_container_add(GTK_CONTAINER(scrolled_window), text_view);
    gtk_container_add(GTK_CONTAINER(queue_window), scrolled_window);

    // Display the results in the text view
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(text_view));
    GtkTextIter iter;
    gtk_text_buffer_get_iter_at_offset(buffer, &iter, 0);  // Get the starting point of the buffer

    // Generate the queue content
    gchar *result_text = g_strdup("Borrow Request Queue:\n");
    QueueNode *current = borrowQueue.head;

    while (current != NULL)
    {
        USER user = current->data;
        gchar *user_info = g_strdup_printf("User ID: %d\nName: %s\nRequested Book ID: %d\n",
                                          user.userID, user.name, user.requestBOOKID);
        result_text = g_strjoin("", result_text, user_info, NULL);
        g_free(user_info);
        current = current->next;
    }

    // Set the content in the text buffer
    gtk_text_buffer_insert(buffer, &iter, result_text, -1);
    g_free(result_text);

    // Show the new window
    gtk_widget_show_all(queue_window);
}



void display_recently_returned(GtkWidget *widget, gpointer data)
{
    // Create a new window
    GtkWidget *stack_window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(stack_window), "Recently Returned Books");
    gtk_window_set_default_size(GTK_WINDOW(stack_window), 400, 300);  // Set the size of the new window

    // Create a scrolled window for the stack display
    GtkWidget *scrolled_window = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled_window), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);

    // Create a text view to show the results
    GtkWidget *text_view = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(text_view), FALSE);  // Make the text view non-editable
    gtk_container_add(GTK_CONTAINER(scrolled_window), text_view);
    gtk_container_add(GTK_CONTAINER(stack_window), scrolled_window);

    // Display the results in the text view
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(text_view));
    GtkTextIter iter;
    gtk_text_buffer_get_iter_at_offset(buffer, &iter, 0);  // Get the starting point of the buffer

    // Generate the stack content
    gchar *result_text = g_strdup("Books in the stack:\n");
    node *current = returnStack.top;

    while (current != NULL)
    {
        gchar *book_info = g_strdup_printf("\nBook ID: %d\nBook Title: %s\nAuthor Name: %s\nAvailability: %s\n",
                                          current->data.bookID, current->data.bookTITLE, current->data.authorNAME,
                                          current->data.availSTATUS ? "Yes" : "No");
        result_text = g_strjoin("", result_text, book_info, NULL);
        g_free(book_info);
        current = current->next;
    }

    // Set the content in the text buffer
    gtk_text_buffer_insert(buffer, &iter, result_text, -1);
    g_free(result_text);

    // Show the new window
    gtk_widget_show_all(stack_window);
}



void add_book(GtkWidget *widget, gpointer data) {
    // Get the input from the text entries
    GtkEntry *id_entry = GTK_ENTRY(data);
    const char *book_id = gtk_entry_get_text(id_entry);
    
    // Retrieve the title and author entry widgets from the user data
    GtkEntry *title_entry = GTK_ENTRY(g_object_get_data(G_OBJECT(id_entry), "title_entry"));
    const char *title = gtk_entry_get_text(title_entry);
    
    GtkEntry *author_entry = GTK_ENTRY(g_object_get_data(G_OBJECT(id_entry), "author_entry"));
    const char *author = gtk_entry_get_text(author_entry);
    
    // Check if the entries are empty
    if (strlen(book_id) == 0 || strlen(title) == 0 || strlen(author) == 0) {
        // Optionally, you could show a dialog to notify the user
        printf("All fields must be filled.\n");
        return;  // Don't proceed if any field is empty
    }

    // Open the file for appending
    FILE *file = fopen("book.txt", "a");
    if (file != NULL) {
        // Write the new book info to the file
        fprintf(file, "%s %s %s %d\n", book_id, title, author, 1);
        fclose(file);
        
        // Optionally, show a message to the user that the book was added
        printf("Book added successfully!\n");
    } else {
        // Error handling if the file cannot be opened
        printf("Error opening file.\n");
    }
    
    // Clear the text entries after adding the book
    gtk_entry_set_text(id_entry, "");
    gtk_entry_set_text(title_entry, "");
    gtk_entry_set_text(author_entry, "");
}


void borrow_book(GtkWidget *widget, gpointer data) {
    // Extract the input fields and result label from the data
    GtkWidget **widgets = (GtkWidget **)data;
    GtkEntry *user_id_entry = GTK_ENTRY(widgets[0]);
    GtkEntry *username_entry = GTK_ENTRY(widgets[1]);
    GtkEntry *requested_book_id_entry = GTK_ENTRY(widgets[2]);
    GtkLabel *result_label = GTK_LABEL(widgets[3]);

    // Get user input
    const char *user_id_text = gtk_entry_get_text(user_id_entry);
    const char *username = gtk_entry_get_text(username_entry);
    const char *book_id_text = gtk_entry_get_text(requested_book_id_entry);

    // Validate input fields
    if (strlen(user_id_text) == 0 || strlen(username) == 0 || strlen(book_id_text) == 0) {
        gtk_label_set_text(result_label, "Please enter valid User ID, Username, and Book ID.");
        return;
    }

    int user_id = atoi(user_id_text);
    int requested_book_id = atoi(book_id_text);

    // Initialize book and user structures
    BOOK bbook;
    USER user = {user_id, "", requested_book_id};
    strcpy(user.name, username);

    bool found = false;
    bool borrowed = false;
    char line[256];

    // Open the file to search and modify it
    FILE *file = fopen("book.txt", "r");
    FILE *tempfile = fopen("temp.txt", "w");
    if (!file || !tempfile) {
        gtk_label_set_text(result_label, "Error opening the book inventory.");
        if (file) fclose(file);
        if (tempfile) fclose(tempfile);
        return;
    }

    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%d %s %s %d", &bbook.bookID, bbook.bookTITLE, bbook.authorNAME, (int *)&bbook.availSTATUS);

        // If the book matches the requested book ID
        if (bbook.bookID == requested_book_id) {
            found = true;

            if (bbook.availSTATUS == 1) {
                // Book is available, set status to 0 and allow borrowing
                bbook.availSTATUS = 0;
                borrowed = true;
                gtk_label_set_text(result_label, "The book has been successfully borrowed.");
            } else {
                // Book is not available
                Enqueue(&borrowQueue, user);
                gtk_label_set_text(result_label, "The book is not available at the moment. Added to the borrow queue.");
            }
        }

        // Write updated or unchanged book data to temp file
        fprintf(tempfile, "%d %s %s %d\n", bbook.bookID, bbook.bookTITLE, bbook.authorNAME, bbook.availSTATUS);
    }

    fclose(file);
    fclose(tempfile);

    // Replace the original file with the updated temp file
    remove("book.txt");
    rename("temp.txt", "book.txt");

    if (!found) {
        gtk_label_set_text(result_label, "The requested book was not found.");
    }

    // Clear the input fields after action
    gtk_entry_set_text(user_id_entry, "");
    gtk_entry_set_text(username_entry, "");
    gtk_entry_set_text(requested_book_id_entry, "");
}


void search_book(GtkWidget *widget, gpointer data) {
    // Extract the input fields and result label from the data
    GtkWidget **widgets = (GtkWidget **)data;
    GtkEntry *search_book_entry = GTK_ENTRY(widgets[0]);
    GtkLabel *search_result_label = GTK_LABEL(widgets[1]);

    // Get the book title from the entry
    const char *book_title = gtk_entry_get_text(search_book_entry);

    // Open the file to search for the book
    FILE *file = fopen("book.txt", "r");
    if (!file) {
        gtk_label_set_text(search_result_label, "Unable to open the library's inventory.");
        return;
    }

    // Read through the file to search for the book
    char line[256];
    BOOK sbook;
    bool found = false;
    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%d %s %s %d", &sbook.bookID, sbook.bookTITLE, sbook.authorNAME, (int *)&sbook.availSTATUS);

        if (strcmp(book_title, sbook.bookTITLE) == 0) {
            found = true;
            char result[512];
            snprintf(result, sizeof(result),
                     "Book ID: %d\n"
                     "Book Title: %s\n"
                     "Book Author: %s\n"
                     "Availability: %s",
                     sbook.bookID,
                     sbook.bookTITLE,
                     sbook.authorNAME,
                     sbook.availSTATUS ? "Available" : "Not Available");
            gtk_label_set_text(search_result_label, result);
            fclose(file);
            gtk_entry_set_text(search_book_entry, "");
            return;
        }
    }
    fclose(file);

    // If no book is found
    gtk_label_set_text(search_result_label, "Book not found.");
    gtk_entry_set_text(search_book_entry, "");
}
    void return_book(GtkWidget *widget, gpointer data) {
    // Get the book ID from the user input
    GtkEntry *return_book_id_entry = GTK_ENTRY(data);
    const char *book_id_text = gtk_entry_get_text(return_book_id_entry);
    int book_id = atoi(book_id_text);
    BOOK returned_book;

    // Ensure that book ID is valid
    if (book_id == 0) {
        // Show an error if the book ID is invalid
        GtkWidget *return_result_label = GTK_WIDGET(g_object_get_data(G_OBJECT(widget), "return_result_label"));
        gtk_label_set_text(GTK_LABEL(return_result_label), "Please enter a valid Book ID.");
        return;
    }

    FILE *file, *tempfile;
    BOOK rbook;
    char line[100];
    bool book_found = false;

    // Open the book.txt file and check for errors
    file = fopen("book.txt", "r");
    if (file == NULL) {
        GtkWidget *return_result_label = GTK_WIDGET(g_object_get_data(G_OBJECT(widget), "return_result_label"));
        gtk_label_set_text(GTK_LABEL(return_result_label), "Unable to open the library's inventory.");
        return;
    }

    // Open a temporary file to write modified data
    tempfile = fopen("temp.txt", "w");
    if (tempfile == NULL) {
        fclose(file);
        GtkWidget *return_result_label = GTK_WIDGET(g_object_get_data(G_OBJECT(widget), "return_result_label"));
        gtk_label_set_text(GTK_LABEL(return_result_label), "Unable to open temporary file.");
        return;
    }

    // Process the file and update the availability of the book
    while (fgets(line, sizeof(line), file)) {
        // Modify the sscanf to read the title and author correctly even if they contain spaces
        int avail_status;
        char book_title[100], author_name[100];

        // Use "%d %99[^\n] %99[^\n] %d" to handle titles and authors with spaces
        sscanf(line, "%d %s %s %d", &rbook.bookID, book_title, author_name, (int *)&avail_status);

        // Copy the title and author correctly
        strncpy(rbook.bookTITLE, book_title, sizeof(rbook.bookTITLE) - 1);
        rbook.bookTITLE[sizeof(rbook.bookTITLE) - 1] = '\0'; // Ensure null-termination

        strncpy(rbook.authorNAME, author_name, sizeof(rbook.authorNAME) - 1);
        rbook.authorNAME[sizeof(rbook.authorNAME) - 1] = '\0'; // Ensure null-termination

        rbook.availSTATUS = avail_status;

        // If the book matches the one being returned, mark it as available
        if (rbook.bookID == book_id) { 
            rbook.availSTATUS = 1; returned_book = rbook; // Set availability to 1 (book returned)
            book_found = true;
        }

        // Write the book information back to the temporary file
        fprintf(tempfile, "%d %s %s %d\n", rbook.bookID, rbook.bookTITLE, rbook.authorNAME, rbook.availSTATUS);
    }

    fclose(file);
    fclose(tempfile);

    if (!book_found) {
        // Show an error if the book was not found in the inventory
        GtkWidget *return_result_label = GTK_WIDGET(g_object_get_data(G_OBJECT(widget), "return_result_label"));
        gtk_label_set_text(GTK_LABEL(return_result_label), "The book was not found in the inventory.");
        return;
    }

    // Replace the original book.txt with the modified temp.txt
    remove("book.txt");
    rename("temp.txt", "book.txt");

    // Add the returned book to the recently returned stack
      // Initialize the book with ID and avail status
   
    Push(returned_book, &returnStack); // Push the book to the stack

    // Display success message in the GTK app
    GtkWidget *return_result_label = GTK_WIDGET(g_object_get_data(G_OBJECT(widget), "return_result_label"));
    gtk_label_set_text(GTK_LABEL(return_result_label), "The book has been successfully returned.");
}

void ProcessBorrowRequests(stack *s, Queue *q, GtkWidget *label) {
    BOOK cbook;
    USER cuser;
    bool found;
    char line1[100], line2[100];

    // Check for valid stack and queue
    if (!q || !s) {
        gtk_label_set_text(GTK_LABEL(label), "Invalid stack or queue.");
        return;
    }

    if (!q->head) {
        gtk_label_set_text(GTK_LABEL(label), "The queue is empty, no processing...");
        return;
    }

    if (!s->top) {
        gtk_label_set_text(GTK_LABEL(label), "The stack is empty.");
        return;
    }

    // Open necessary files
    FILE *tempstackfile = fopen("stemp.txt", "w");
    FILE *tempqueuefile = fopen("qtemp.txt", "w");
    FILE *stackfile = fopen("stack.txt", "r");
    FILE *queuefile = fopen("queue.txt", "r");

    if (!tempstackfile || !tempqueuefile || !stackfile || !queuefile) {
        gtk_label_set_text(GTK_LABEL(label), "Error opening files.");
        if (tempstackfile) fclose(tempstackfile);
        if (tempqueuefile) fclose(tempqueuefile);
        if (stackfile) fclose(stackfile);
        if (queuefile) fclose(queuefile);
        return;
    }

    // Update the label to indicate that we're starting the process
    gtk_label_set_text(GTK_LABEL(label), "Processing borrow requests...");

    while (fgets(line1, sizeof(line1), queuefile)) {
        sscanf(line1, "%d %s %d", &cuser.userID, cuser.name, &cuser.requestBOOKID);
        found = false;
        rewind(stackfile);

        while (fgets(line2, sizeof(line2), stackfile)) {
            sscanf(line2, "%d %s %s %d", &cbook.bookID, cbook.bookTITLE, cbook.authorNAME, (int *)&cbook.availSTATUS);

            if (cuser.requestBOOKID == cbook.bookID) {
                if (cbook.availSTATUS == 1) { // Book is available
                    // Borrow the book (mark as unavailable)
                    cbook.availSTATUS = 0;

                    // Update the book status in the stack (mark it as borrowed)
                    Push(cbook, s); // Add it back to the stack with updated status
                    found = true;
                    
                    // Update the label to show a successful borrow
                    char msg[256];
                    snprintf(msg, sizeof(msg), "Book borrowed: %s\n", cbook.bookTITLE);
                    gtk_label_set_text(GTK_LABEL(label), msg);
                    
                    // Remove borrowed book from stack (since it's borrowed, should be removed)
                    Pop(s,cbook); // Pop the book from the stack, indicating it's no longer available

                    // Optionally: Add the book to the recently returned stack if needed (track the borrowed ones)
                    Push(cbook, &returnStack); // Assuming returnStack is the stack for recently returned books.
                }
            }

            if (!found) {
                // Write back the book to the temporary stack file if not borrowed
                fprintf(tempstackfile, "%d %s %s %d\n", cbook.bookID, cbook.bookTITLE, cbook.authorNAME, cbook.availSTATUS);
            }
        }

        // If the book was not found, write the user back to the temp queue file
        if (!found) {
            fprintf(tempqueuefile, "%d %s %d\n", cuser.userID, cuser.name, cuser.requestBOOKID);
        }
    }

    // Close all files
    fclose(queuefile);
    fclose(stackfile);
    fclose(tempqueuefile);
    fclose(tempstackfile);

    // Replace the original files with the temporary files
    remove("stack.txt");
    remove("queue.txt");
    rename("stemp.txt", "stack.txt");
    rename("qtemp.txt", "queue.txt");

    // Reinitialize stack and queue
    InitStack(s);
    stackfile = fopen("stack.txt", "r");
    if (stackfile) {
        char line[100];
        while (fgets(line, sizeof(line), stackfile)) {
            sscanf(line, "%d %s %s %d", &cbook.bookID, cbook.bookTITLE, cbook.authorNAME, (int *)&cbook.availSTATUS);
            Push(cbook, s);
        }
        fclose(stackfile);
    }

    InitQueue(q);

    queuefile = fopen("queue.txt", "r");
    if (queuefile) {
        char line[100];
        while (fgets(line, sizeof(line), queuefile)) {
            sscanf(line, "%d %s %d", &cuser.userID, cuser.name, &cuser.requestBOOKID);
            Enqueue(q, cuser);
        }
        fclose(queuefile);
    }

    // Final message in the GTK label after processing is complete
    gtk_label_set_text(GTK_LABEL(label), "Borrow requests processed.");
}
void process_borrow_requests(GtkWidget *widget, gpointer data)
{
    // Assuming 'data' contains the GTK label widget, which is where we will show the messages
    GtkWidget *label = GTK_WIDGET(data);

    // Call the ProcessBorrowRequests function, passing the label as part of the callback
    ProcessBorrowRequests(&returnStack, &borrowQueue, label);
}