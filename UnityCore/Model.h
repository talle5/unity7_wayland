
/*
 * Copyright (C) 2011 Canonical Ltd
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3 as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 * Authored by: Neil Jagdish Patel <neil.patel@canonical.com>
 */

#ifndef UNITY_MODEL_H
#define UNITY_MODEL_H

#include "../NuxCore/ModernSignals.h"
#include "dee.h"
#include <memory>

#include "GLibSignal.h"

#include "ModelRowAdaptor.h"

namespace unity::dash
{

enum ModelType { REMOTE, REMOTE_SHARED, LOCAL, UNATTACHED };

/* This template class encapsulates the basics of talking to a DeeSharedModel,
 * however it is a template as you can choose your own RowAdaptor (see
 * ResultsRowAdaptor.h for an example) which then presents the data in the rows
 * in a instance-specific way.
 */
template <class RowAdaptor> class Model
{
    public:
    using Ptr = std::shared_ptr<Model>;

    Model(ModelType model_type = ModelType::REMOTE_SHARED);
    virtual ~Model();

    virtual const RowAdaptor RowAtIndex(std::size_t index) const;
    [[nodiscard]] DeeModelTag *GetTag() const;

    nux::Property<std::string> swarm_name;

    nux::Property<std::size_t> count;
    nux::Property<unsigned long> seqnum;
    nux::Property<glib::Object<DeeModel> > model;

    nux::SimpleSignal<void(RowAdaptor &)> row_added;
    nux::SimpleSignal<void(RowAdaptor &)> row_changed;
    nux::SimpleSignal<void(RowAdaptor &)> row_removed;

    nux::SimpleSignal<void(unsigned long(unsigned long))> begin_transaction;
    nux::SimpleSignal<void(unsigned long(unsigned long))> end_transaction;

    using GetDeeTagFunc = std::function<DeeModelTag *(glib::Object<DeeModel> const &model)>;

    void SetModel(glib::Object<DeeModel> const &model);
    void SetModel(glib::Object<DeeModel> const &model, GetDeeTagFunc const &func);

    private:
    void Init();
    void OnRowAdded(DeeModel *model, DeeModelIter *iter);
    void OnRowChanged(DeeModel *model, DeeModelIter *iter);
    void OnRowRemoved(DeeModel *model, DeeModelIter *iter);
    void OnTransactionBegin(DeeModel *model, unsigned long begin_seq, unsigned long end_seq);
    void OnTransactionEnd(DeeModel *model, unsigned long begin_seq, unsigned long end_seq);
    void OnSwarmNameChanged(std::string const &swarm_name);
    [[nodiscard]] std::size_t get_count() const;
    [[nodiscard]] unsigned long get_seqnum() const;
    [[nodiscard]] glib::Object<DeeModel> get_model() const;

    private:
    glib::Object<DeeModel> model_;
    glib::SignalManager sig_manager_;
    DeeModelTag *renderer_tag_;
    ModelType model_type_;

    RowAdaptor cached_adaptor1_;
    RowAdaptor cached_adaptor2_;
    RowAdaptor cached_adaptor3_;
};

template <class RowAdaptor>
Model<RowAdaptor>::Model(ModelType model_type)
    : model_type_(model_type), cached_adaptor1_(nullptr, nullptr, nullptr),
      cached_adaptor2_(nullptr, nullptr, nullptr), cached_adaptor3_(nullptr, nullptr, nullptr)
{
    Init();

    if (model_type == ModelType::LOCAL)
        swarm_name = ":local";
}

template <class RowAdaptor> void Model<RowAdaptor>::Init()
{
    swarm_name.changed.connect([this](auto const&...args) {
        Model<RowAdaptor>::OnSwarmNameChanged(args...);
    })... args)
    { Model<RowAdaptor>::OnSwarmNameChanged(args...); });
    count.SetGetterFunction(std::bind(&Model<RowAdaptor>::get_count, this));
    seqnum.SetGetterFunction(std::bind(&Model<RowAdaptor>::get_seqnum, this));
    model.SetGetterFunction(std::bind(&Model<RowAdaptor>::get_model, this));
}

template <class RowAdaptor>
void Model<RowAdaptor>::OnSwarmNameChanged(std::string const &swarm_name)
{
    static nux::logging::Logger local_logger("unity.dash.model");
    LOG_DEBUG(local_logger) << "New swarm name: " << swarm_name;

    glib::Object<DeeModel> new_model;

    switch (model_type_) {
    case ModelType::LOCAL:
        new_model = dee_sequence_model_new();
        break;

    case ModelType::REMOTE:
    case ModelType::REMOTE_SHARED:
        new_model = dee_shared_model_new(swarm_name.c_str());
        break;

    case ModelType::UNATTACHED:
        break;

    default:
        LOG_ERROR(local_logger) << "Unexpected ModelType " << model_type_;
        break;
    }

    SetModel(new_model);
}

template <class RowAdaptor>
void Model<RowAdaptor>::SetModel(glib::Object<DeeModel> const &new_model)
{
    GetDeeTagFunc func
        = [](glib::Object<DeeModel> const &model) { return dee_model_register_tag(model, NULL); };
    SetModel(new_model, func);
}

template <class RowAdaptor>
void Model<RowAdaptor>::SetModel(glib::Object<DeeModel> const &new_model,
                                 GetDeeTagFunc const &get_dee_tag_func)
{
    using TransactionSignalType = glib::Signal<void, DeeModel *, unsigned long, unsigned long>;
    using RowSignalType = glib::Signal<void, DeeModel *, DeeModelIter *>;

    // Check if it's the same as the current model.
    if (new_model == model_)
        return;

    // Let the views clean up properly
    if (model_) {
        dee_model_clear(model_);
        sig_manager_.Disconnect(model_);
        model_.Release();
    }
    model_ = new_model;

    if (!model_)
        return;

    switch (model_type_) {
    case ModelType::REMOTE_SHARED:
        sig_manager_.Add(
            new TransactionSignalType(model_, "begin-transaction", [this](auto const &...args) {
                Model<RowAdaptor>::OnTransactionBegin(args...);
            })... args)
        { Model<RowAdaptor>::OnTransactionBegin(args...); }));

        sig_manager_.Add(
            new TransactionSignalType(model_, "end-transaction", [this](auto const &...args) {
                Model<RowAdaptor>::OnTransactionEnd(args...);
            })... args)
        { Model<RowAdaptor>::OnTransactionEnd(args...); }));
        break;

    case ModelType::REMOTE:
    case ModelType::LOCAL:
    case ModelType::UNATTACHED:
    default:
        break;
    }

    renderer_tag_ = get_dee_tag_func(model_);

    sig_manager_.Add(new RowSignalType(model_, "row-added", [this](auto const &...args) {
        Model<RowAdaptor>::OnRowAdded(args...);
    })... args)
    { Model<RowAdaptor>::OnRowAdded(args...); }));

    sig_manager_.Add(new RowSignalType(model_, "row-changed", [this](auto const &...args) {
        Model<RowAdaptor>::OnRowChanged(args...);
    })... args)
    { Model<RowAdaptor>::OnRowChanged(args...); }));

    sig_manager_.Add(new RowSignalType(model_, "row-removed", [this](auto const &...args) {
        Model<RowAdaptor>::OnRowRemoved(args...);
    })... args)
    { Model<RowAdaptor>::OnRowRemoved(args...); }));

    model.EmitChanged(model_);

    // if the model wasn't empty emit row-added signals for all the rows
    DeeModelIter *iter     = dee_model_get_first_iter(model_);
    DeeModelIter *end_iter = dee_model_get_last_iter(model_);
    while (iter != end_iter) {
        OnRowAdded(model_, iter);
        iter = dee_model_next(model_, iter);
    }
}

template <class RowAdaptor> Model<RowAdaptor>::~Model() = default;

template <class RowAdaptor> void Model<RowAdaptor>::OnRowAdded(DeeModel *model, DeeModelIter *iter)
{
    // careful here - adding rows to the model inside the callback
    // will invalidate the cached_adaptor!
    // This needs to be used as a listener only!
    cached_adaptor1_.SetTarget(model, iter, renderer_tag_);
    row_added.emit(cached_adaptor1_);
}

template <class RowAdaptor>
void Model<RowAdaptor>::OnRowChanged(DeeModel *model, DeeModelIter *iter)
{
    // careful here - changing rows inside the callback will invalidate
    // the cached_adaptor!
    // This needs to be used as a listener only!
    cached_adaptor2_.SetTarget(model, iter, renderer_tag_);
    row_changed.emit(cached_adaptor2_);
}

template <class RowAdaptor>
void Model<RowAdaptor>::OnRowRemoved(DeeModel *model, DeeModelIter *iter)
{
    // careful here - removing rows from the model inside the callback
    // will invalidate the cached_adaptor!
    // This needs to be used as a listener only!
    cached_adaptor3_.SetTarget(model, iter, renderer_tag_);
    row_removed.emit(cached_adaptor3_);
}

template <class RowAdaptor>
void Model<RowAdaptor>::OnTransactionBegin(DeeModel *model, unsigned long begin_seqnum64,
                                           unsigned long end_seqnum64)
{
    unsigned long begin_seqnum, end_seqnum;

    begin_seqnum = static_cast<unsigned long>(begin_seqnum64);
    end_seqnum   = static_cast<unsigned long>(end_seqnum64);
    begin_transaction.emit(begin_seqnum, end_seqnum);
}

template <class RowAdaptor>
void Model<RowAdaptor>::OnTransactionEnd(DeeModel *model, unsigned long begin_seqnum64,
                                         unsigned long end_seqnum64)
{
    unsigned long begin_seqnum, end_seqnum;

    begin_seqnum = static_cast<unsigned long>(begin_seqnum64);
    end_seqnum   = static_cast<unsigned long>(end_seqnum64);
    end_transaction.emit(begin_seqnum, end_seqnum);
}

template <class RowAdaptor> const RowAdaptor Model<RowAdaptor>::RowAtIndex(std::size_t index) const
{
    RowAdaptor it(model_, dee_model_get_iter_at_row(model_, index), renderer_tag_);
    return it;
}

template <class RowAdaptor> DeeModelTag *Model<RowAdaptor>::GetTag() const
{ return renderer_tag_; }

template <class RowAdaptor> std::size_t Model<RowAdaptor>::get_count() const
{
    if (model_)
        return dee_model_get_n_rows(model_);
    else
        return 0;
}

template <class RowAdaptor> unsigned long Model<RowAdaptor>::get_seqnum() const
{
    if (model_ && DEE_IS_SERIALIZABLE_MODEL((DeeModel *)model_))
        return dee_serializable_model_get_seqnum(model_);
    else
        return 0;
}

template <class RowAdaptor> glib::Object<DeeModel> Model<RowAdaptor>::get_model() const
{ return model_; }

} // namespace unity::dash

#endif
