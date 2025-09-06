#include "../app.h"
#include "scene_startup.h"

bool versions_table(struct app *app)
{
    int shop_count = array_length(app->sheetManager.SpecialShop);
    int column_count = 3;

    ImGui::Begin("SpecialShop", NULL);

    if (ImGui::BeginTable("SpecialShops", column_count, ImGuiTableFlags_Resizable)) {

        ImGui::TableSetupColumn("#", ImGuiTableColumnFlags_WidthFixed, 25.0);
        ImGui::TableSetupColumn("Name");
        ImGui::TableSetupColumn("Count");
        ImGui::TableHeadersRow();

        ImGuiListClipper clipper;
        clipper.Begin(shop_count);
        while (clipper.Step()) {
            for (int i=clipper.DisplayStart; i < clipper.DisplayEnd; i++) {
                struct SpecialShop *shop = app->sheetManager.SpecialShop + i;
                ImGui::TableNextRow();

                ImGui::TableNextColumn();
                ImGui::Text("%zu", shop->id);

                ImGui::TableNextColumn();
                if (shop->name.data && shop->name.length) {
                    ImGui::TextUnformatted(shop->name.data, shop->name.data + shop->name.length);
                }
            }
        }
        ImGui::EndTable();
    }

    ImGui::End();

    return true;
}

bool items_table(struct app *app)
{
    int item_count = array_length(app->sheetManager.Item);
    int column_count = 5;

    ImGui::Begin("Item", NULL);

    if (ImGui::BeginTable("Items", column_count, ImGuiTableFlags_Resizable)) {
        ImGui::TableSetupColumn("#", ImGuiTableColumnFlags_WidthFixed, 25.0);
        ImGui::TableSetupColumn("Name");
        ImGui::TableSetupColumn("UI Category");
        ImGui::TableSetupColumn("Search Category");
        ImGui::TableSetupColumn("Description");
        ImGui::TableHeadersRow();

        ImGuiListClipper clipper;
        clipper.Begin(item_count);
        while(clipper.Step()) {
            for (int i=clipper.DisplayStart; i < clipper.DisplayEnd; i++) {
                struct Item *item = app->sheetManager.Item + i;
                hashmap_key32 key = hashmap_hash32(item->uiCategoryId);
                struct ItemUICategory *uiCategory = (struct ItemUICategory *)hashmap_get(&(app->sheetManager.ItemUICategoryIndex), key);
                struct ItemSearchCategory *searchCategory = (struct ItemSearchCategory *)hashmap_get(&(app->sheetManager.ItemSearchCategoryIndex), hashmap_hash32(item->searchCategoryId));

                ImGui::TableNextRow();

                ImGui::TableNextColumn();
                ImGui::Text("%zu", item->id);

                ImGui::TableNextColumn();
                ImGui::TextUnformatted(item->name.data, item->name.data + item->name.length);

                ImGui::TableNextColumn();
                if (uiCategory) {
                    ImGui::TextUnformatted(uiCategory->name.data, uiCategory->name.data + uiCategory->name.length);
                }

                ImGui::TableNextColumn();
                if (searchCategory) {
                    ImGui::TextUnformatted(searchCategory->name.data, searchCategory->name.data + searchCategory->name.length);
                }

                ImGui::TableNextColumn();
                ImGui::TextUnformatted(item->description.data, item->description.data + item->description.length);
            }
        }
        ImGui::EndTable();
    }

    ImGui::End();

    return true;
}




