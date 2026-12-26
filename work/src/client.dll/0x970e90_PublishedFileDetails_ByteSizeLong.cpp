// src: RTTI PublishedFileDetails, published_file_details.proto
#include "published_file_details.pb.h"
#include <google/protobuf/wire_format.h>
#include <google/protobuf/wire_format_lite_inl.h>

size_t PublishedFileDetails::ByteSizeLong() const {
  using google::protobuf::Bits;
  size_t total_size = 0;

  if (_internal_metadata_.have_unknown_fields()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        _internal_metadata_.unknown_fields());
  }
  // repeated .PublishedFileDetails.Preview previews = 51;
  {
    unsigned int count = static_cast<unsigned int>(this->previews_size());
    total_size += 2UL * count;
    for (unsigned int i = 0; i < count; i++) {
      total_size +=
        ::google::protobuf::internal::WireFormatLite::MessageSize(
          this->previews(static_cast<int>(i)));
    }
  }

  // repeated .PublishedFileDetails.Tag tags = 52;
  {
    unsigned int count = static_cast<unsigned int>(this->tags_size());
    total_size += 2UL * count;
    for (unsigned int i = 0; i < count; i++) {
      total_size +=
        ::google::protobuf::internal::WireFormatLite::MessageSize(
          this->tags(static_cast<int>(i)));
    }
  }

  // repeated .PublishedFileDetails.Child children = 53;
  {
    unsigned int count = static_cast<unsigned int>(this->children_size());
    total_size += 2UL * count;
    for (unsigned int i = 0; i < count; i++) {
      total_size +=
        ::google::protobuf::internal::WireFormatLite::MessageSize(
          this->children(static_cast<int>(i)));
    }
  }

  // repeated .PublishedFileDetails.KVTag kvtags = 54;
  {
    unsigned int count = static_cast<unsigned int>(this->kvtags_size());
    total_size += 2UL * count;
    for (unsigned int i = 0; i < count; i++) {
      total_size +=
        ::google::protobuf::internal::WireFormatLite::MessageSize(
          this->kvtags(static_cast<int>(i)));
    }
  }

  if (_has_bits_[0 / 32] & 255u) {
    // optional string filename = 7;
    if (has_filename()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->filename());
    }

    // optional string file_url = 10;
    if (has_file_url()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->file_url());
    }

    // optional string preview_url = 11;
    if (has_preview_url()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->preview_url());
    }

    // optional string youtubevideoid = 12;
    if (has_youtubevideoid()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->youtubevideoid());
    }

    // optional string url = 13;
    if (has_url()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->url());
    }

    // optional string title = 16;
    if (has_title()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->title());
    }

    // optional string file_description = 17;
    if (has_file_description()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->file_description());
    }

    // optional string short_description = 18;
    if (has_short_description()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->short_description());
    }

  }
  if (_has_bits_[8 / 32] & 65280u) {
    // optional string ban_reason = 29;
    if (has_ban_reason()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->ban_reason());
    }

    // optional string app_name = 33;
    if (has_app_name()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->app_name());
    }

    // optional string image_url = 45;
    if (has_image_url()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->image_url());
    }

    // optional string shortcutname = 48;
    if (has_shortcutname()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->shortcutname());
    }

    // optional .PublishedFileDetails.VoteData vote_data = 55;
    if (has_vote_data()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::MessageSize(
          *this->vote_data_);
    }

    // optional uint64 publishedfileid = 2;
    if (has_publishedfileid()) {
      // Protobuf 3.5.1 VarintSize64 uses the highest set bit to count
      // seven-bit groups. Setting the low bit also handles zero.
      const auto value = publishedfileid() | 1;
      const unsigned high = static_cast<unsigned>(value >> 32);
      const unsigned highestBit = high == 0
          ? Bits::Log2FloorNonZero(static_cast<unsigned>(value))
          : 32 + Bits::Log2FloorNonZero(high);
      total_size += 1 + static_cast<size_t>((highestBit * 9 + 73) / 64);
    }

    // optional uint32 result = 1;
    if (has_result()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->result());
    }

    // optional uint32 creator_appid = 4;
    if (has_creator_appid()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->creator_appid());
    }

  }
  if (_has_bits_[16 / 32] & 16711680u) {
    // optional fixed64 creator = 3;
    if (has_creator()) {
      total_size += 1 + 8;
    }

    // optional uint32 consumer_appid = 5;
    if (has_consumer_appid()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->consumer_appid());
    }

    // optional uint32 consumer_shortcutid = 6;
    if (has_consumer_shortcutid()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->consumer_shortcutid());
    }

    // optional uint64 file_size = 8;
    if (has_file_size()) {
      // Protobuf 3.5.1 VarintSize64 uses the highest set bit to count
      // seven-bit groups. Setting the low bit also handles zero.
      const auto value = file_size() | 1;
      const unsigned high = static_cast<unsigned>(value >> 32);
      const unsigned highestBit = high == 0
          ? Bits::Log2FloorNonZero(static_cast<unsigned>(value))
          : 32 + Bits::Log2FloorNonZero(high);
      total_size += 1 + static_cast<size_t>((highestBit * 9 + 73) / 64);
    }

    // optional uint64 preview_file_size = 9;
    if (has_preview_file_size()) {
      // Protobuf 3.5.1 VarintSize64 uses the highest set bit to count
      // seven-bit groups. Setting the low bit also handles zero.
      const auto value = preview_file_size() | 1;
      const unsigned high = static_cast<unsigned>(value >> 32);
      const unsigned highestBit = high == 0
          ? Bits::Log2FloorNonZero(static_cast<unsigned>(value))
          : 32 + Bits::Log2FloorNonZero(high);
      total_size += 1 + static_cast<size_t>((highestBit * 9 + 73) / 64);
    }

    // optional fixed64 hcontent_file = 14;
    if (has_hcontent_file()) {
      total_size += 1 + 8;
    }

    // optional fixed64 hcontent_preview = 15;
    if (has_hcontent_preview()) {
      total_size += 1 + 8;
    }

    // optional uint32 time_created = 19;
    if (has_time_created()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->time_created());
    }

  }
  if (_has_bits_[24 / 32] & 4278190080u) {
    // optional uint32 time_updated = 20;
    if (has_time_updated()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->time_updated());
    }

    // optional uint32 visibility = 21;
    if (has_visibility()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->visibility());
    }

    // optional uint32 flags = 22;
    if (has_flags()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->flags());
    }

    // optional bool workshop_file = 23;
    if (has_workshop_file()) {
      total_size += 2 + 1;
    }

    // optional bool workshop_accepted = 24;
    if (has_workshop_accepted()) {
      total_size += 2 + 1;
    }

    // optional bool show_subscribe_all = 25;
    if (has_show_subscribe_all()) {
      total_size += 2 + 1;
    }

    // optional bool banned = 28;
    if (has_banned()) {
      total_size += 2 + 1;
    }

    // optional int32 num_comments_developer = 26;
    if (has_num_comments_developer()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->num_comments_developer());
    }

  }
  if (_has_bits_[32 / 32] & 255u) {
    // optional fixed64 banner = 30;
    if (has_banner()) {
      total_size += 2 + 8;
    }

    // optional int32 num_comments_public = 27;
    if (has_num_comments_public()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->num_comments_public());
    }

    // optional uint32 file_type = 34;
    if (has_file_type()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->file_type());
    }

    // optional uint32 subscriptions = 36;
    if (has_subscriptions()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->subscriptions());
    }

    // optional bool can_be_deleted = 31;
    if (has_can_be_deleted()) {
      total_size += 2 + 1;
    }

    // optional bool incompatible = 32;
    if (has_incompatible()) {
      total_size += 2 + 1;
    }

    // optional bool can_subscribe = 35;
    if (has_can_subscribe()) {
      total_size += 2 + 1;
    }

    // optional bool spoiler_tag = 46;
    if (has_spoiler_tag()) {
      total_size += 2 + 1;
    }

  }
  if (_has_bits_[40 / 32] & 65280u) {
    // optional uint32 favorited = 37;
    if (has_favorited()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->favorited());
    }

    // optional uint32 followers = 38;
    if (has_followers()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->followers());
    }

    // optional uint32 lifetime_subscriptions = 39;
    if (has_lifetime_subscriptions()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->lifetime_subscriptions());
    }

    // optional uint32 lifetime_favorited = 40;
    if (has_lifetime_favorited()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->lifetime_favorited());
    }

    // optional uint32 lifetime_followers = 41;
    if (has_lifetime_followers()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->lifetime_followers());
    }

    // optional uint32 views = 42;
    if (has_views()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->views());
    }

    // optional uint32 image_width = 43;
    if (has_image_width()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->image_width());
    }

    // optional uint32 image_height = 44;
    if (has_image_height()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->image_height());
    }

  }
  if (_has_bits_[48 / 32] & 983040u) {
    // optional uint32 shortcutid = 47;
    if (has_shortcutid()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->shortcutid());
    }

    // optional uint32 num_children = 49;
    if (has_num_children()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->num_children());
    }

    // optional uint32 num_reports = 50;
    if (has_num_reports()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->num_reports());
    }

    // optional uint32 time_subscribed = 56;
    if (has_time_subscribed()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->time_subscribed());
    }

  }
  int cached_size = ::google::protobuf::internal::ToCachedSize(total_size);
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = cached_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
