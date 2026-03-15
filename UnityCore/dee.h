#ifndef DEE_STUB_H
#define DEE_STUB_H

#include <vector>
#include <string>
#include <functional>

// Tipos básicos para compatibilidade com o UnityCore
using gpointer = void*;
using DeeModel = struct _DeeModel;
using DeeModelIter = struct _DeeModelIter;
using DeeModelTag = struct _DeeModelTag;

extern "C" {
DeeModelIter* dee_model_get_first_iter(DeeModel* self);
DeeModelIter* dee_model_get_last_iter(DeeModel* self);
}

namespace dee {

// Simula uma linha da "tabela" do Dee
struct Row {
    std::string id;
    std::string icon_path;
    std::string name;
};

class SharedModel {
public:
    using RowAddedCallback = std::function<void(const Row&)>;

    // Adiciona um ícone ao modelo e dispara o "sinal"
    void append_row(const std::string& id, const std::string& path, const std::string& name) {
        Row new_row = {.id=id, .icon_path=path, .name=name};
        rows_.push_back(new_row);
        if (on_row_added) on_row_added(new_row);
    }

    [[nodiscard]] const std::vector<Row>& get_rows() const { return rows_; }

    // Simulação do sistema de sinais da GLib/Dee
    RowAddedCallback on_row_added;

private:
    std::vector<Row> rows_;
};

} // namespace dee

#endif