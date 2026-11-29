#include "WarehouseAnalytics.h"
#include <algorithm>
#include <functional>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <ranges>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

    struct StringHash {
        using is_transparent = void;

        [[nodiscard]] size_t operator()(std::string_view txt) const {
            return std::hash<std::string_view>{}(txt);
        }
    };

    std::vector<std::shared_ptr<Product>> collectValidProducts(const Collection<std::shared_ptr<Product>>& catalog) {
        std::vector<std::shared_ptr<Product>> result;
        std::ranges::for_each(catalog, [&result](const std::shared_ptr<Product>& item) {
            if (item != nullptr) {
                result.push_back(item);
            }
            });
        return result;
    }

}

void WarehouseAnalytics::groupProductsByCategory(const Collection<std::shared_ptr<Product>>& catalog) {
    std::cout << "\n--- Группировка грузов по отраслевым категориям (std::map) ---\n";
    std::map<std::string, std::vector<std::shared_ptr<Product>>, std::less<>> groups;

    std::ranges::for_each(catalog, [&groups](const std::shared_ptr<Product>& item) {
        if (item != nullptr) {
            groups[item->getCategory()].push_back(item);
        }
        });

    if (groups.empty()) {
        std::cout << "Каталог пуст.\n";
        return;
    }

    std::ranges::for_each(groups, [](const auto& entry) {
        std::cout << "Категория \"" << entry.first << "\" (позиций: " << entry.second.size() << "):\n";
        for (const auto& prod : entry.second) {
            std::cout << "  * [" << prod->getSku() << "] " << prod->getName()
                << " | Масса: " << prod->getWeight() << " кг\n";
        }
        });
}

void WarehouseAnalytics::findTopExpensiveProducts(const Collection<std::shared_ptr<Product>>& catalog, size_t topN) {
    std::cout << "\n--- Топ-" << topN << " грузов по суточной стоимости хранения (std::sort) ---\n";
    auto items = collectValidProducts(catalog);
    if (items.empty()) {
        std::cout << "Каталог пуст.\n";
        return;
    }

    std::ranges::sort(items,
        [](const std::shared_ptr<Product>& a, const std::shared_ptr<Product>& b) {
            return a->calculateDailyStorageCost() > b->calculateDailyStorageCost();
        });

    const size_t limit = std::min(topN, items.size());
    std::cout << std::fixed << std::setprecision(2);
    for (size_t i = 0; i < limit; ++i) {
        std::cout << (i + 1) << ". [" << items[i]->getSku() << "] " << items[i]->getName()
            << " | Тариф: " << items[i]->calculateDailyStorageCost() << " руб./сут.\n";
    }
}

void WarehouseAnalytics::countHeavyProducts(const Collection<std::shared_ptr<Product>>& catalog, double minWeight) {
    std::cout << "\n--- Подсчет крупнотоннажных грузов массой > " << minWeight << " кг (std::count_if) ---\n";
    const auto count = std::ranges::count_if(catalog,
        [minWeight](const std::shared_ptr<Product>& item) {
            return item != nullptr && item->getWeight() > minWeight;
        });
    std::cout << "Найдено грузов, превышающих порог массы: " << count << "\n";
}

void WarehouseAnalytics::findMinMaxWeightProducts(const Collection<std::shared_ptr<Product>>& catalog) {
    std::cout << "\n--- Поиск самого легкого и самого тяжелого груза (std::min_element / std::max_element) ---\n";
    const auto items = collectValidProducts(catalog);
    if (items.empty()) {
        std::cout << "Каталог пуст.\n";
        return;
    }

    const auto byWeight = [](const std::shared_ptr<Product>& a, const std::shared_ptr<Product>& b) {
        return a->getWeight() < b->getWeight();
        };

    const auto minIt = std::ranges::min_element(items, byWeight);
    const auto maxIt = std::ranges::max_element(items, byWeight);

    std::cout << "Мин. масса: [" << (*minIt)->getSku() << "] " << (*minIt)->getName()
        << " (" << (*minIt)->getWeight() << " кг)\n";
    std::cout << "Макс. масса: [" << (*maxIt)->getSku() << "] " << (*maxIt)->getName()
        << " (" << (*maxIt)->getWeight() << " кг)\n";
}

void WarehouseAnalytics::listUniqueCategories(const Collection<std::shared_ptr<Product>>& catalog) {
    std::cout << "\n--- Уникальные категории номенклатуры (std::set) ---\n";
    std::set<std::string, std::less<>> categories;

    std::ranges::for_each(catalog, [&categories](const std::shared_ptr<Product>& item) {
        if (item != nullptr) {
            categories.insert(item->getCategory());
        }
        });

    if (categories.empty()) {
        std::cout << "Категории не найдены.\n";
        return;
    }

    std::ranges::for_each(categories, [](const std::string& cat) {
        std::cout << "- " << cat << "\n";
        });
}

void WarehouseAnalytics::calculateStorageStatistics(const Collection<std::shared_ptr<Product>>& catalog) {
    std::cout << "\n--- Сводная статистика номенклатуры (std::accumulate) ---\n";
    const auto items = collectValidProducts(catalog);
    if (items.empty()) {
        std::cout << "Каталог пуст.\n";
        return;
    }

    const double totalWeight = std::accumulate(items.begin(), items.end(), 0.0,
        [](double sum, const std::shared_ptr<Product>& item) {
            return sum + item->getWeight();
        });

    const double totalDailyCost = std::accumulate(items.begin(), items.end(), 0.0,
        [](double sum, const std::shared_ptr<Product>& item) {
            return sum + item->calculateDailyStorageCost();
        });

    const auto count = static_cast<double>(items.size());
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Всего позиций в каталоге: " << items.size() << "\n";
    std::cout << "Общая масса номенклатуры: " << totalWeight << " кг (средняя: " << (totalWeight / count) << " кг)\n";
    std::cout << "Суммарный суточный тариф: " << totalDailyCost << " руб. (средний: " << (totalDailyCost / count) << " руб.)\n";
}

void WarehouseAnalytics::findProductBySkuIndex(const Collection<std::shared_ptr<Product>>& catalog, std::string_view sku) {
    std::cout << "\n--- Быстрый поиск по индексу артикулов (std::unordered_map + std::find_if) ---\n";
    std::unordered_map<std::string, std::shared_ptr<Product>, StringHash, std::equal_to<>> skuIndex;

    std::ranges::for_each(catalog, [&skuIndex](const std::shared_ptr<Product>& item) {
        if (item != nullptr) {
            skuIndex.try_emplace(item->getSku(), item);
        }
        });

    const auto it = std::ranges::find_if(skuIndex, [sku](const auto& pair) {
        return pair.first == sku;
        });

    if (it != skuIndex.end()) {
        std::cout << "Найдена позиция: " << *it->second
            << " | Тип: " << it->second->getProductType() << "\n";
    }
    else {
        std::cout << "Товар с артикулом \"" << sku << "\" не найден в индексе.\n";
    }
}