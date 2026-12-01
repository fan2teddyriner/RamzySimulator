#define MARKET_CAP 1900
typedef struct {
    int initialized, count, window, free_signs, buys, month, uses[32];
    Person people[MARKET_CAP];
    signed char owner[MARKET_CAP]; /* 0 libre, 1..9 société, -1 écurie, -2 retiré */
    struct { char name[32]; int buyer; i64 price; } bid[NROS];
    int pm_party, pm_index, appointed, optional, deputies[NPARTY+1], election;
    int cabinet[16], cabinet_count;
    signed char policy[38];
    i64 draft_start; /* début de l’extension, aligné comme la sauvegarde précédente */
    int draft_year, draft_mask, draft_closed, annual[30];
    i64 manor_pending;
    int manor_night;
    int ballot_day, ballot_cycle, endorsements, declaration[NPARTY], signatures[NPARTY], clear_notice;
    int office, invitation, portfolio, president_party, trust_pres, trust_pm, month_gov;
    int adopted[50], voted[50], suggestion, suggestion_pos, cabinet_person[14], cabinet_party[14];
    unsigned long long quest_paid;
    int active_challenges[5];
    i64 quest_start[5];
    int quest_tracking;
    /* Extension alignée après le dernier format de sauvegarde. */
    i64 ticket_key;
    char nominee[NPARTY][64], results_name[NPARTY][64], incumbent_name[64], rebel_name[64];
    int forming_cabinet, primary_host, incumbent_terms, members, primary_end, primary_winner, primary_join, primary_debate;
    int rebel_party, rebel_slot, rebel_draw, result_party[NPARTY], debate_ms, debate_turn, debate_answer;
    float primary_target;int confirmed_primaries,camps[3],camp_host[3],camp_win[3],retired_tickets;float camp_share[3];int primary_day,arena_target,hp[NPARTY+1];float debate_points[NPARTY+1], primary_result[NPARTY+1];
    i64 annual_roll;
    int ballon_year, sudoku_year, sudoku_tries, sudoku_result;
    unsigned char solution[729], puzzle[729], entries[729], errors[729];
    int platform[9], extra_vote[9], extra_adopt[9];
    unsigned char law_state[9], law_weeks[9];signed char law_policy[9];
    i64 contract_version;
    int expires[MARKET_CAP], weekly_pay[MARKET_CAP];
    i64 tutorial_active;
    i64 real_names;
} Season;
