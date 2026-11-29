#pragma once
#include "Collection.h"
#include "Product.h"
#include <cstddef>
#include <memory>
#include <string_view>

class WarehouseAnalytics {
public:
    static void groupProductsByCategory(const Collection<std::shared_ptr<Product>>& catalog);
    static void findTopExpensiveProducts(const Collection<std::shared_ptr<Product>>& catalog, size_t topN);
    static void countHeavyProducts(const Collection<std::shared_ptr<Product>>& catalog, double minWeight);
    static void findMinMaxWeightProducts(const Collection<std::shared_ptr<Product>>& catalog);
    static void listUniqueCategories(const Collection<std::shared_ptr<Product>>& catalog);
    static void calculateStorageStatistics(const Collection<std::shared_ptr<Product>>& catalog);
    static void findProductBySkuIndex(const Collection<std::shared_ptr<Product>>& catalog, std::string_view sku);
};
