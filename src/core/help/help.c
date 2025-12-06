#include "help.h"

typedef struct {
    char *usage;
    char *description;
} HelpEntry;

static void printBanner()
{
    Style_setTextColor(YellowBright);
    Style_setBold(true);
    printf("====================================================\n");

    Style_setTextColorRGB(255, 199, 95);
    printf(" ('-. .-.   ('-.             _ (`-.  \n");
    printf("( OO )  / _(  OO)           ( (OO  ) \n");
    printf(",-. ,--.(,------.,--.     _.`     \\ \n");
    printf("|  | |  | |  .---'|  |.-')(__...--'' \n");
    printf("|   .|  | |  |    |  | OO )|  /  | | \n");
    printf("|       |(|  '--. |  |`-' ||  |_.' | \n");
    printf("|  .-.  | |  .--'(|  '---.'|  .___.' \n");
    printf("|  | |  | |  `---.|      | |  |      \n");
    printf("`--' `--' `------'`------' `--'      \n");

    Style_setTextColor(CyanBright);
    printf("             Daftar Perintah Groddit\n");

    Style_setTextColor(YellowBright);
    printf("====================================================\n");
    Style_resetStyle();
    printf("\n");
}

static void printSection(char *title, HelpEntry *entries, int count)
{
    Style_setTextColor(YellowBright);
    Style_setBold(true);
    printf("%s\n", title);
    Style_resetStyle();

    for (int i = 0; i < count; i++) {
        printf("  - ");
        Style_setTextColor(CyanBright);
        Style_setBold(true);
        printf("%s", entries[i].usage);
        Style_resetStyle();
        printf(": %s\n", entries[i].description);
    }

    printf("\n");
}

void help() 
{
    printf("\n");
    printBanner();

    Style_setDim(true);
    printf("Akhiri setiap perintah dengan ';'. Parameter ditulis dalam <> (contoh: PROFILE <nama>).\n\n");
    Style_resetStyle();

    HelpEntry akun[] = {
        {"REGISTER", "Daftar akun baru."},
        {"LOGIN", "Masuk menggunakan kredensial yang sudah terdaftar."},
        {"LOGOUT", "Keluar dari sesi pengguna aktif."},
        {"QUIT", "Keluar dari aplikasi Groddit."}
    };
    printSection("Akun & Sesi", akun, sizeof akun / sizeof akun[0]);

    HelpEntry profilSosial[] = {
        {"PROFILE <nama>", "Lihat profilmu atau pengguna lain."},
        {"FOLLOW <nama>", "Mulai mengikuti pengguna."},
        {"UNFOLLOW <nama>", "Berhenti mengikuti pengguna."},
        {"FOLLOWERS <nama>", "Tampilkan daftar pengikut sebuah akun."},
        {"FOLLOWING <nama>", "Tampilkan daftar akun yang diikuti."},
        {"FRIEND_RECOMMENDATION", "Dapatkan rekomendasi akun untuk diikuti."}
    };
    printSection("Profil & Sosial", profilSosial, sizeof profilSosial / sizeof profilSosial[0]);

    HelpEntry post[] = {
        {"POST", "Buat post baru."},
        {"VIEW_POST <post_id>", "Lihat detail sebuah post beserta komentarnya."},
        {"DELETE_POST <post_id>", "Hapus post milikmu."}
    };
    printSection("Post", post, sizeof post / sizeof post[0]);

    HelpEntry subgroddit[] = {
        {"VIEW_ALL_SUBGRODDIT", "Lihat semua subgroddit yang ada di Groddit."},
        {"CREATE_SUBGRODDIT <r/nama_subgroddit>", "Buat subgroddit baru (wajib diawali 'r/')."},
        {"VIEW_SUBGRODDIT <r/nama_subgroddit> <HOT|NEW> <INCR|DECR>", "Jelajahi subgroddit dengan mode dan urutan tertentu."}
    };
    printSection("Subgroddit", subgroddit, sizeof subgroddit / sizeof subgroddit[0]);

    HelpEntry komentar[] = {
        {"COMMENT <post_id> <parent_comment_id/-1>", "Tambahkan komentar; gunakan -1 untuk komentar langsung pada post."},
        {"DELETE_COMMENT <post_id> <comment_id>", "Hapus komentar yang kamu buat."}
    };
    printSection("Komentar", komentar, sizeof komentar / sizeof komentar[0]);

    HelpEntry voting[] = {
        {"UPVOTE_POST <post_id>", "Berikan upvote pada post."},
        {"DOWNVOTE_POST <post_id>", "Berikan downvote pada post."},
        {"UNDO_VOTE_POST <post_id>", "Batalkan vote pada post."},
        {"UPVOTE_COMMENT <post_id> <comment_id>", "Berikan upvote pada komentar."},
        {"DOWNVOTE_COMMENT <post_id> <comment_id>", "Berikan downvote pada komentar."},
        {"UNDO_VOTE_COMMENT <post_id> <comment_id>", "Batalkan vote pada komentar."}
    };
    printSection("Voting", voting, sizeof voting / sizeof voting[0]);

    HelpEntry feedPencarian[] = {
        {"SHOW_FEED <LATEST|NEWEST> <limit>", "Lihat feed dari akun yang diikuti dengan batas jumlah hasil."},
        {"SEARCH_USER <keyword>", "Cari pengguna berdasarkan nama."},
        {"SEARCH_POST <keyword>", "Cari post berdasarkan judul atau konten."},
        {"SEARCH_SUBGRODDIT <keyword>", "Cari subgroddit berdasarkan nama."}
    };
    printSection("Feed & Pencarian", feedPencarian, sizeof feedPencarian / sizeof feedPencarian[0]);

    HelpEntry penyimpanan[] = {
        {"SAVE", "Simpan seluruh data saat ini ke folder konfigurasi."},
        {"LOAD", "Muat data dari folder konfigurasi."}
    };
    printSection("Penyimpanan", penyimpanan, sizeof penyimpanan / sizeof penyimpanan[0]);

    HelpEntry bantuan[] = {
        {"HELP", "Tampilkan ringkasan perintah ini."}
    };
    printSection("Bantuan", bantuan, sizeof bantuan / sizeof bantuan[0]);

    Style_resetStyle();
}
