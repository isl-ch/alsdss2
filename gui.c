/*
 * gui.c - GTK3 GUI for History of Algeria Database
 * Compile: gcc -o history_gui gui.c $(pkg-config --cflags --libs gtk+-3.0)
 */
#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ── Include the project modules (same chain as main.c) ── */
#include "tree.c"
#include "recursion.c"

/* ── Global data ── */
static TList *g_s = NULL;       /* personality names+defs */
static TList *g_a = NULL;       /* personality dates */
static TList *g_merged = NULL;  /* merged list */

/* ── Reload data from file ── */
static void reload_data() {
    FILE *f = fopen("sample.txt", "r");
    if (!f) return;
    g_s = getPersonality(f);
    g_a = getDatePersonality(f);
    fclose(f);
    g_merged = mergeNodes(g_s, g_a);
}

/* ── CSS styling ── */
static void apply_css(GtkWidget *widget) {
    GtkCssProvider *provider = gtk_css_provider_new();
    const char *css =
        "window { background-color: #1a1a2e; }"
        "headerbar { background: linear-gradient(135deg, #16213e, #0f3460); "
        "            border-bottom: 2px solid #e94560; }"
        "headerbar label, headerbar .title { color: #e8e8e8; font-weight: bold; }"
        ".sidebar { background-color: #16213e; border-right: 2px solid #0f3460; }"
        ".sidebar button { background: transparent; color: #a8a8b8; "
        "                   border: none; border-radius: 8px; padding: 12px 16px; "
        "                   margin: 2px 8px; font-size: 13px; "
        "                   transition: all 200ms ease; }"
        ".sidebar button:hover { background-color: #0f3460; color: #e94560; }"
        ".sidebar button:checked, .sidebar button:active "
        "  { background-color: #e94560; color: white; font-weight: bold; }"
        ".sidebar label.title { color: #e94560; font-size: 11px; "
        "                       font-weight: bold; padding: 16px 16px 4px 16px; }"
        ".content { background-color: #1a1a2e; padding: 20px; }"
        ".card { background-color: #16213e; border-radius: 12px; "
        "        padding: 16px; margin: 8px 0; }"
        ".card label { color: #e8e8e8; }"
        ".card .name { color: #e94560; font-weight: bold; font-size: 15px; }"
        ".card .dates { color: #53d8a8; font-size: 12px; }"
        ".card .def { color: #c8c8d8; font-size: 12px; }"
        "textview { background-color: #0d1117; color: #c9d1d9; "
        "           font-family: monospace; font-size: 13px; }"
        "textview text { background-color: #0d1117; color: #c9d1d9; }"
        "entry { background-color: #0d1117; color: #c9d1d9; "
        "        border: 1px solid #30363d; border-radius: 6px; padding: 8px; }"
        "button.action { background: linear-gradient(135deg, #e94560, #c23152); "
        "                color: white; border: none; border-radius: 8px; "
        "                padding: 10px 20px; font-weight: bold; }"
        "button.action:hover { background: linear-gradient(135deg, #ff6b81, #e94560); }"
        "label.section-title { color: #e94560; font-size: 18px; "
        "                      font-weight: bold; margin-bottom: 12px; }"
        "label.info { color: #8b949e; font-size: 12px; }"
        "scrolledwindow { background-color: transparent; }"
        ".search-bar entry { background-color: #0d1117; color: #c9d1d9; "
        "                     border: 1px solid #e94560; border-radius: 20px; "
        "                     padding: 8px 16px; }";
    gtk_css_provider_load_from_data(provider, css, -1, NULL);
    GdkScreen *screen = gdk_screen_get_default();
    gtk_style_context_add_provider_for_screen(screen,
        GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(provider);
}

/* ── Create a personality card widget ── */
static GtkWidget *create_card(TList *node) {
    GtkWidget *frame = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    GtkStyleContext *ctx = gtk_widget_get_style_context(frame);
    gtk_style_context_add_class(ctx, "card");

    GtkWidget *name_label = gtk_label_new(node->name);
    gtk_widget_set_halign(name_label, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(name_label), "name");

    char dates[50];
    snprintf(dates, 50, "Born: %s  |  Died: %s",
             strlen(node->DoB) ? node->DoB : "N/A",
             strlen(node->DoD) ? node->DoD : "N/A");
    GtkWidget *dates_label = gtk_label_new(dates);
    gtk_widget_set_halign(dates_label, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(dates_label), "dates");

    GtkWidget *def_label = gtk_label_new(node->definition);
    gtk_label_set_line_wrap(GTK_LABEL(def_label), TRUE);
    gtk_label_set_max_width_chars(GTK_LABEL(def_label), 80);
    gtk_widget_set_halign(def_label, GTK_ALIGN_START);
    gtk_style_context_add_class(gtk_widget_get_style_context(def_label), "def");

    gtk_box_pack_start(GTK_BOX(frame), name_label, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(frame), dates_label, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(frame), def_label, FALSE, FALSE, 0);
    return frame;
}

/* ── Populate a scrollable list with personality cards ── */
static void populate_list(GtkWidget *list_box, TList *data) {
    /* Remove old children */
    GList *children = gtk_container_get_children(GTK_CONTAINER(list_box));
    for (GList *l = children; l; l = l->next)
        gtk_widget_destroy(GTK_WIDGET(l->data));
    g_list_free(children);
    /* Add new cards */
    for (TList *n = data; n; n = n->next) {
        GtkWidget *card = create_card(n);
        gtk_box_pack_start(GTK_BOX(list_box), card, FALSE, FALSE, 0);
    }
    gtk_widget_show_all(list_box);
}

/* ── Show text output in the output text view ── */
static GtkWidget *g_output_view = NULL;
static void clear_output() {
    GtkTextBuffer *buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(g_output_view));
    gtk_text_buffer_set_text(buf, "", -1);
}
static void append_output(const char *text) {
    GtkTextBuffer *buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(g_output_view));
    GtkTextIter end;
    gtk_text_buffer_get_end_iter(buf, &end);
    gtk_text_buffer_insert(buf, &end, text, -1);
}

/* ── Notebook/Stack for switching views ── */
static GtkWidget *g_stack = NULL;
static GtkWidget *g_list_box = NULL;

/* ── Callbacks ── */
static void on_show_all(GtkWidget *w, gpointer data) {
    populate_list(g_list_box, g_merged);
    gtk_stack_set_visible_child_name(GTK_STACK(g_stack), "list");
}

static void on_sort_alpha(GtkWidget *w, gpointer data) {
    g_merged = sortWords(g_merged);
    populate_list(g_list_box, g_merged);
    gtk_stack_set_visible_child_name(GTK_STACK(g_stack), "list");
}

static void on_sort_age(GtkWidget *w, gpointer data) {
    g_merged = sortPersonality(g_merged);
    populate_list(g_list_box, g_merged);
    gtk_stack_set_visible_child_name(GTK_STACK(g_stack), "list");
}

static void on_sort_length(GtkWidget *w, gpointer data) {
    g_merged = sortWords2(g_merged);
    populate_list(g_list_box, g_merged);
    gtk_stack_set_visible_child_name(GTK_STACK(g_stack), "list");
}

static void on_find_palindromes(GtkWidget *w, gpointer data) {
    clear_output();
    TList *pals = palindromeName(g_merged);
    if (pals) {
        for (TList *n = pals; n; n = n->next) {
            char line[200];
            snprintf(line, 200, "Palindrome: %s\n", n->name);
            append_output(line);
        }
    } else {
        append_output("No palindromes found.\n");
    }
    gtk_stack_set_visible_child_name(GTK_STACK(g_stack), "output");
}

static void on_tree_info(GtkWidget *w, gpointer data) {
    clear_output();
    TStack *stk = toStack(g_merged);
    TTree *tr = toTree(stk);
    char buf[100];
    snprintf(buf, 100, "Tree Height: %d\nTree Size: %d\n\n",
             treeHeight(tr), treeSize(tr));
    append_output(buf);
    snprintf(buf, 100, "Balanced: %s\n\n", isBalancedBST(tr) ? "Yes" : "No");
    append_output(buf);
    append_output("In-Order Traversal:\n");
    /* Manual in-order to output view */
    TList *list = s2l(stk);
    list = sortWords(list);
    for (TList *n = list; n; n = n->next) {
        char line[200];
        snprintf(line, 200, "  %s (%s - %s)\n", n->name, n->DoB, n->DoD);
        append_output(line);
    }
    gtk_stack_set_visible_child_name(GTK_STACK(g_stack), "output");
}

static void on_overlapping(GtkWidget *w, gpointer data) {
    clear_output();
    append_output("=== Overlapping Lifetimes ===\n\n");
    for (TList *n1 = g_merged; n1; n1 = n1->next) {
        int y1s = atoi(n1->DoB);
        int y1e = strlen(n1->DoD) > 4 ? atoi(n1->DoD + 6) : atoi(n1->DoD);
        if (y1e == 0) y1e = y1s;
        for (TList *n2 = n1->next; n2; n2 = n2->next) {
            int y2s = atoi(n2->DoB);
            int y2e = strlen(n2->DoD) > 4 ? atoi(n2->DoD + 6) : atoi(n2->DoD);
            if (y2e == 0) y2e = y2s;
            if (y1s <= y2e && y2s <= y1e) {
                char line[200];
                snprintf(line, 200, "  %s (%d-%d) <-> %s (%d-%d)\n",
                         n1->name, y1s, y1e, n2->name, y2s, y2e);
                append_output(line);
            }
        }
    }
    gtk_stack_set_visible_child_name(GTK_STACK(g_stack), "output");
}

/* ── Search entry callback ── */
static GtkWidget *g_search_entry = NULL;
static void on_search(GtkWidget *w, gpointer data) {
    const char *query = gtk_entry_get_text(GTK_ENTRY(g_search_entry));
    if (strlen(query) == 0) { populate_list(g_list_box, g_merged); return; }
    TList *found = findPersonality(g_merged, (char *)query);
    if (found) {
        TList *single = copyNode(found);
        single->next = NULL;
        populate_list(g_list_box, single);
    } else {
        /* Try keyword search */
        TList *results = countPersonality(g_merged, (char *)query);
        if (results) populate_list(g_list_box, results);
        else {
            GList *children = gtk_container_get_children(GTK_CONTAINER(g_list_box));
            for (GList *l = children; l; l = l->next)
                gtk_widget_destroy(GTK_WIDGET(l->data));
            g_list_free(children);
            GtkWidget *lbl = gtk_label_new("No results found.");
            gtk_style_context_add_class(gtk_widget_get_style_context(lbl), "info");
            gtk_box_pack_start(GTK_BOX(g_list_box), lbl, FALSE, FALSE, 20);
            gtk_widget_show_all(g_list_box);
        }
    }
    gtk_stack_set_visible_child_name(GTK_STACK(g_stack), "list");
}

/* ── Add personality dialog ── */
static void on_add_personality(GtkWidget *w, gpointer parent) {
    GtkWidget *dialog = gtk_dialog_new_with_buttons("Add Personality",
        GTK_WINDOW(parent), GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
        "Cancel", GTK_RESPONSE_CANCEL, "Add", GTK_RESPONSE_ACCEPT, NULL);
    GtkWidget *content = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_container_set_border_width(GTK_CONTAINER(content), 16);

    GtkWidget *name_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(name_entry), "Name");
    GtkWidget *dob_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(dob_entry), "Date of Birth (e.g. 1920)");
    GtkWidget *dod_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(dod_entry), "Date of Death (e.g. 25/09/1956)");
    GtkWidget *def_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(def_entry), "Definition");

    gtk_box_pack_start(GTK_BOX(content), name_entry, FALSE, FALSE, 4);
    gtk_box_pack_start(GTK_BOX(content), dob_entry, FALSE, FALSE, 4);
    gtk_box_pack_start(GTK_BOX(content), dod_entry, FALSE, FALSE, 4);
    gtk_box_pack_start(GTK_BOX(content), def_entry, FALSE, FALSE, 4);
    gtk_widget_show_all(dialog);

    if (gtk_dialog_run(GTK_DIALOG(dialog)) == GTK_RESPONSE_ACCEPT) {
        const char *n = gtk_entry_get_text(GTK_ENTRY(name_entry));
        const char *dob = gtk_entry_get_text(GTK_ENTRY(dob_entry));
        const char *dod = gtk_entry_get_text(GTK_ENTRY(dod_entry));
        const char *def = gtk_entry_get_text(GTK_ENTRY(def_entry));
        FILE *f = fopen("sample.txt", "r+");
        if (f) {
            addPersonality(f, &g_s, &g_a, (char*)n, (char*)dob, (char*)dod, (char*)def);
            reload_data();
            populate_list(g_list_box, g_merged);
        }
    }
    gtk_widget_destroy(dialog);
}

/* ── Delete personality dialog ── */
static void on_delete_personality(GtkWidget *w, gpointer parent) {
    GtkWidget *dialog = gtk_dialog_new_with_buttons("Delete Personality",
        GTK_WINDOW(parent), GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
        "Cancel", GTK_RESPONSE_CANCEL, "Delete", GTK_RESPONSE_ACCEPT, NULL);
    GtkWidget *content = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_container_set_border_width(GTK_CONTAINER(content), 16);
    GtkWidget *name_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(name_entry), "Name to delete");
    gtk_box_pack_start(GTK_BOX(content), name_entry, FALSE, FALSE, 4);
    gtk_widget_show_all(dialog);

    if (gtk_dialog_run(GTK_DIALOG(dialog)) == GTK_RESPONSE_ACCEPT) {
        const char *n = gtk_entry_get_text(GTK_ENTRY(name_entry));
        FILE *f = fopen("sample.txt", "r+");
        if (f) {
            deletePersonality(f, g_s, g_a, (char*)n);
            reload_data();
            populate_list(g_list_box, g_merged);
        }
    }
    gtk_widget_destroy(dialog);
}

/* ── Build the GUI ── */
static void activate(GtkApplication *app, gpointer user_data) {
    reload_data();

    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "History of Algeria Database");
    gtk_window_set_default_size(GTK_WINDOW(window), 1100, 700);
    apply_css(window);

    /* Main horizontal layout: sidebar | content */
    GtkWidget *hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_container_add(GTK_CONTAINER(window), hbox);

    /* ── Sidebar ── */
    GtkWidget *sidebar = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_size_request(sidebar, 220, -1);
    gtk_style_context_add_class(gtk_widget_get_style_context(sidebar), "sidebar");

    GtkWidget *logo = gtk_label_new("🇩🇿 ALGERIA DB");
    gtk_style_context_add_class(gtk_widget_get_style_context(logo), "title");
    gtk_box_pack_start(GTK_BOX(sidebar), logo, FALSE, FALSE, 8);

    GtkWidget *sep1 = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(sidebar), sep1, FALSE, FALSE, 4);

    /* Section: View */
    GtkWidget *view_lbl = gtk_label_new("VIEW");
    gtk_style_context_add_class(gtk_widget_get_style_context(view_lbl), "title");
    gtk_widget_set_halign(view_lbl, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(sidebar), view_lbl, FALSE, FALSE, 0);

    GtkWidget *btn_all = gtk_button_new_with_label("📋 All Personalities");
    GtkWidget *btn_tree = gtk_button_new_with_label("🌳 Tree Info");
    GtkWidget *btn_overlap = gtk_button_new_with_label("🔗 Overlapping Lives");
    GtkWidget *btn_palindrome = gtk_button_new_with_label("🔄 Palindromes");

    g_signal_connect(btn_all, "clicked", G_CALLBACK(on_show_all), NULL);
    g_signal_connect(btn_tree, "clicked", G_CALLBACK(on_tree_info), NULL);
    g_signal_connect(btn_overlap, "clicked", G_CALLBACK(on_overlapping), NULL);
    g_signal_connect(btn_palindrome, "clicked", G_CALLBACK(on_find_palindromes), NULL);

    gtk_box_pack_start(GTK_BOX(sidebar), btn_all, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(sidebar), btn_tree, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(sidebar), btn_overlap, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(sidebar), btn_palindrome, FALSE, FALSE, 0);

    /* Section: Sort */
    GtkWidget *sort_lbl = gtk_label_new("SORT");
    gtk_style_context_add_class(gtk_widget_get_style_context(sort_lbl), "title");
    gtk_widget_set_halign(sort_lbl, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(sidebar), sort_lbl, FALSE, FALSE, 0);

    GtkWidget *btn_salpha = gtk_button_new_with_label("🔤 Alphabetical");
    GtkWidget *btn_sage = gtk_button_new_with_label("👴 By Age");
    GtkWidget *btn_slen = gtk_button_new_with_label("📏 By Name Length");

    g_signal_connect(btn_salpha, "clicked", G_CALLBACK(on_sort_alpha), NULL);
    g_signal_connect(btn_sage, "clicked", G_CALLBACK(on_sort_age), NULL);
    g_signal_connect(btn_slen, "clicked", G_CALLBACK(on_sort_length), NULL);

    gtk_box_pack_start(GTK_BOX(sidebar), btn_salpha, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(sidebar), btn_sage, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(sidebar), btn_slen, FALSE, FALSE, 0);

    /* Section: Manage */
    GtkWidget *manage_lbl = gtk_label_new("MANAGE");
    gtk_style_context_add_class(gtk_widget_get_style_context(manage_lbl), "title");
    gtk_widget_set_halign(manage_lbl, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(sidebar), manage_lbl, FALSE, FALSE, 0);

    GtkWidget *btn_add = gtk_button_new_with_label("➕ Add Personality");
    GtkWidget *btn_del = gtk_button_new_with_label("🗑️ Delete Personality");

    g_signal_connect(btn_add, "clicked", G_CALLBACK(on_add_personality), window);
    g_signal_connect(btn_del, "clicked", G_CALLBACK(on_delete_personality), window);

    gtk_box_pack_start(GTK_BOX(sidebar), btn_add, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(sidebar), btn_del, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(hbox), sidebar, FALSE, FALSE, 0);

    /* ── Content area ── */
    GtkWidget *content_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_style_context_add_class(gtk_widget_get_style_context(content_box), "content");
    gtk_box_pack_start(GTK_BOX(hbox), content_box, TRUE, TRUE, 0);

    /* Search bar */
    GtkWidget *search_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_style_context_add_class(gtk_widget_get_style_context(search_box), "search-bar");
    g_search_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(g_search_entry), "🔍 Search by name or keyword...");
    gtk_widget_set_hexpand(g_search_entry, TRUE);
    GtkWidget *btn_search = gtk_button_new_with_label("Search");
    gtk_style_context_add_class(gtk_widget_get_style_context(btn_search), "action");
    g_signal_connect(btn_search, "clicked", G_CALLBACK(on_search), NULL);
    g_signal_connect(g_search_entry, "activate", G_CALLBACK(on_search), NULL);
    gtk_box_pack_start(GTK_BOX(search_box), g_search_entry, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(search_box), btn_search, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(content_box), search_box, FALSE, FALSE, 0);

    /* Stack for switching between list view and output view */
    g_stack = gtk_stack_new();
    gtk_stack_set_transition_type(GTK_STACK(g_stack), GTK_STACK_TRANSITION_TYPE_CROSSFADE);
    gtk_stack_set_transition_duration(GTK_STACK(g_stack), 200);

    /* List view (scrollable cards) */
    GtkWidget *scroll_list = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_list),
                                   GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    g_list_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_container_add(GTK_CONTAINER(scroll_list), g_list_box);
    gtk_stack_add_named(GTK_STACK(g_stack), scroll_list, "list");

    /* Output text view */
    GtkWidget *scroll_out = gtk_scrolled_window_new(NULL, NULL);
    g_output_view = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(g_output_view), FALSE);
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(g_output_view), GTK_WRAP_WORD);
    gtk_text_view_set_left_margin(GTK_TEXT_VIEW(g_output_view), 16);
    gtk_text_view_set_top_margin(GTK_TEXT_VIEW(g_output_view), 16);
    gtk_container_add(GTK_CONTAINER(scroll_out), g_output_view);
    gtk_stack_add_named(GTK_STACK(g_stack), scroll_out, "output");

    gtk_box_pack_start(GTK_BOX(content_box), g_stack, TRUE, TRUE, 0);

    /* Load initial data */
    populate_list(g_list_box, g_merged);

    gtk_widget_show_all(window);
}

int main(int argc, char **argv) {
    GtkApplication *app = gtk_application_new("dz.history.database",
                                               G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}
