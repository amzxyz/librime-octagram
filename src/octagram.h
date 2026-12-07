#ifndef RIME_OCTAGRAM_H_
#define RIME_OCTAGRAM_H_

#include <rime/common.h>
#include <rime/component.h>
#include <rime/resource.h>
#include <rime/gear/grammar.h>
#include <optional>

namespace rime {

extern const ResourceType kGramDbType;
extern const string kGrammarDefaultLanguage;

class Config;
class GramDb;
struct GrammarConfig;
class OctagramComponent;

#ifdef RIME_HAS_GRAMMAR_WITH_MATCH
class Octagram : public GrammarWithMatch {
#else
class Octagram : public Grammar {
#endif
 public:
  Octagram(Config* config, OctagramComponent* component);
  virtual ~Octagram();
  double Query(const string& context,
               const string& word,
               bool is_rear) override;
#ifdef RIME_HAS_GRAMMAR_WITH_MATCH
  bool HasModel() const override;
  double QueryWithMatch(const string& context,
                        const string& word,
                        bool is_rear,
                        const string& prefix,
                        bool& matched) override;
#endif

 private:
  double Query(const string& context,
               const string& word,
               bool is_rear,
               std::optional<bool>* whole);
  the<GrammarConfig> config_;
  GramDb* db_ = nullptr;
};

class OctagramComponent : public Grammar::Component {
 public:
  OctagramComponent();
  virtual ~OctagramComponent();

  Octagram* Create(Config* config) override;

  GramDb* GetDb(const string& language);

 private:
  map<string, the<GramDb>> db_by_language_;
};

}  // namespace rime

#endif  // RIME_OCTAGRAM_H_
