#include "../app.h"
#include "imgui.h"

static void imgui_TextString(struct string s)
{
    return ImGui::TextUnformatted(s.data, s.data + s.length);
}

bool window_specialshop(struct app *app)
{
    struct {
        const char *label;
        ImGuiTableColumnFlags flags;
        float width;
    } columns[] = {
        {"#", ImGuiTableColumnFlags_WidthFixed, 25.0},
        {"Name"},
        {"Expansion"},
        {"Inventory"},
        {"Currencies"},
        {"NPCs"},
    };
    size_t column_count = 6;

    ImGuiTableFlags table_flags = ImGuiTableFlags_Resizable
            | ImGuiTableFlags_Reorderable
            | ImGuiTableFlags_Hideable
            | ImGuiTableFlags_SortMulti
            | ImGuiTableFlags_RowBg
            | ImGuiTableFlags_Borders
            | ImGuiTableFlags_ScrollY
            | ImGuiTableFlags_NoPadOuterX
            ;

    ImGui::Begin("SpecialShop", NULL);
    if (ImGui::BeginTable("SpecialShops", column_count, table_flags, ImVec2(0, 0))) {
        ImGui::TableSetupScrollFreeze(0, 1); // Make top row always visible
        for (int i=0; i < column_count; i++) {
            ImGui::TableSetupColumn(columns[i].label, columns[i].flags, columns[i].width);
        }
        ImGui::TableHeadersRow();

        ImGuiListClipper clipper;
        clipper.Begin(app->sheets.SpecialShop.count);
        while (clipper.Step()) {
            for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++) {
                struct ShopDetails *details = &app->sheets.SpecialShop.details[i];
                ImGui::TableNextRow();

                //Id
                ImGui::TableNextColumn();
                ImGui::Text("%zu", details->specialShop->id);

                //Name
                ImGui::TableNextColumn();
                if (details->specialShop->name.length) {
                    imgui_TextString(details->specialShop->name);
                }

                //Expansion
                ImGui::TableNextColumn();

                //Inventory
                ImGui::TableNextColumn();
                ImGui::Text("%zu", details->inventoryCount);

                //Currencies
                ImGui::TableNextColumn();

                //NPCs
                ImGui::TableNextColumn();
                struct string *last = NULL;
                int visible_npcs = 3;
                for (int n=0; n < array_length(details->npcDetails) && visible_npcs; n++) {
                    struct NpcDetails *npcDetails = details->npcDetails[n];
                    if (last && string_equals(*last, npcDetails->npc->name)) {
                        continue; // skip dupes
                    }
                    imgui_TextString(npcDetails->npc->name);
                    last = &npcDetails->npc->name;
                    visible_npcs--;
                }

            }

        }
        ImGui::EndTable();
    }
    ImGui::End();

    return true;
}
