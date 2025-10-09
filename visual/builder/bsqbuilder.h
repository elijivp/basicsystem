#ifndef BSHASHBUILDER_H
#define BSHASHBUILDER_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QPoint>
#include <QSize>
#include <QVector>

template <class T> T        bhbkey_pack(const T& key);
template <class T> T        bhbkey_unpack(const QString& str);
template <class T> T        bhbkey_emptyvalue();
template <class T> T        bhbkey_fromproperty(const QVariant& var);

#ifndef BHBKEY_TYPE
#define BHBKEY_TYPE QString
#endif

/// Define your own BHBKEY_TYPE in .pro file 
/// realize your own template functions in your .cpp class
/// Define your own BHBKEY_EMPTY value for ignored fields

typedef BHBKEY_TYPE bhbkey_t;


class QSettings;
class QLineEdit;
class QAbstractButton;
class QSpinBox;
class QDoubleSpinBox;
class QButtonGroup;
class QComboBox;
class QListWidget;
class QAbstractSlider;
class QTabBar;
class QTabWidget;
class QSplitter;
class QxSinglesLV;
class QxSinglesLS;
class QxPairsLV;
class QxPairsLS;
class QxCortages;
class QButtonsBits;

struct  QBGset
{
  enum  { MAX_SIZE=256 };
  QButtonGroup*     group;
  int               count;
  QAbstractButton*  btn[MAX_SIZE];
};

class IBSFeedback
{
public:
  virtual ~IBSFeedback(){}
  virtual void    block(bool){}
  virtual bool    blocked() const { return false; }
  virtual void    onValueLoad()=0;    // no params!
  virtual void    onValueUpdate(const bhbkey_t&)=0;
};

#include "bsqfeedback.h"
#include "bsvst.h"

struct bhbelem_t;
class BSBuilderManualUpdater;

enum BSB_FLAGS {  BSB_NOFLAGS   =0,
                  BSB_PTRLOCAL      =0x1,
                  BSB_DONTPRESELECT =0x2,
                  BSB_GOTODEFAULT   =0x4,
                  BSB_FORCEEMITSUPPRESS  =0x8
               };

class BSBuilderPrivate;
class BSBuilder : public QObject
{
  Q_OBJECT
public:
  explicit BSBuilder(QObject *parent = 0);
  ~BSBuilder();
public:
  enum BS_WRITEMODE { WRITE_OFF, WRITE_MANUAL, WRITE_IMMEDIATE };
  enum  { READ_LAST=-1, READ_INITIAL=-2  };
  bool              setSettings(QString fname, QString prefix, QString firstGroup, BS_WRITEMODE, int section_to_read=READ_LAST, bool directwrite=false);  // own file. if bswritemode == WRITE_OFF, only read is available
  bool              setSettingsNoLoad(QString fname, QString prefix, QString firstGroup, BS_WRITEMODE, bool directwrite=false);  // own file. if bswritemode == WRITE_OFF, only read is available
  bool              setSettings(QSettings*, QString prefix, QString firstGroup, BS_WRITEMODE, int section_to_read=READ_LAST, bool directwrite=false);
  bool              setSettingsNoLoad(QSettings*, QString prefix, QString firstGroup, BS_WRITEMODE, bool directwrite=false);
//  bool              setSettings(const BSBuilder* cpy, bool autoread, BS_WRITEMODE, bool directwrite=false);
  QSettings*        detachSettings();
  
  int               settingsSectionsCount() const;        // -1 if settings not specified
  int               settingsSectionCurrent() const; // -1 if settings not specified
  const QString&    settingsSectionPrefix() const;
  const QString&    settingsSectionInitial() const;
  QString           settingsSectionName() const;
  void              settingsSectionsReview();
  QStringList       settingsSectionsNames();
  int               settingsSectionIndex(QString groupname);  //  -1 if not found
public slots:
  bool              settingsLoadLast(bool restorewdgs=true);
  bool              settingsLoad(QString groupname, bool restorewdgs=true);
  bool              settingsLoad(int section_index, bool restorewdgs=true);
  bool              settingsWStore();               // -1 if settings not specified
  bool              settingsWStoreNew(QString groupname);  // Place "" for numerable group name
  int               settingsRemove(QString groupname, int ifthis_nextload=-1, bool ifthis_restorewdgs=true);
  int               settingsRemove(int section_index, int ifthis_nextload=-1, bool ifthis_restorewdgs=true);    // returns current section
  bool              settingsSectionRename(QString newgroupname);    // returns current section
  void              settingsClearAll();
public:
  QString           settingsRepresent(int section);
  QStringList       settingsRepresent();
public:
  bool              hasValue(const bhbkey_t& key) const;
//  QString           getValue(const bhbkey_t& key) const;
  const QObject*    getValueLinkedObject(const bhbkey_t& key) const;
  QObject*          getValueLinkedObject(const bhbkey_t& key);
  bool              isIgnoredOnWrite(const bhbkey_t& key) const;
  void              setIgnoredOnWrite(const bhbkey_t& key, bool ignored);
public:
  /// Care: builder is not an owner of settingsBox, so he cannot contain and then refresh settings list (and such no slots for it in qcombobox)
  QComboBox*        addStaticSettingsBox(QComboBox* =NULL, unsigned int minWwidth=0, int preselectedIdx=-1); /// -1 for width = no change; -1 for pslIdx = no RLoad section
  bool              updateStaticSettingsBox(QComboBox*, bool doSectionNamesUpdate=false);
public:
  /// sigidx < 0? sig_event(-sigidx, ...)/sig_consequenced(-sigidx, ...)/sig_simple(-sigidx, ...) will be called
  
  /// Buttons
  QAbstractButton*  addButton(const bhbkey_t& key, const QString& text, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QAbstractButton* =NULL, bool applysets=true);
  QAbstractButton*  addCheckButton(const bhbkey_t& key, const QString& text, bool value, bool *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QAbstractButton* =NULL, bool applysets=true);
  QAbstractButton*  addCheckButton(const bhbkey_t& key, int startsfrom, const QString& text, unsigned int  value, unsigned int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QAbstractButton* =NULL, bool applysets=true);
  QAbstractButton*  addCheckButton(const bhbkey_t& key, int startsfrom, const QString& text, int  value, int* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QAbstractButton* =NULL, bool applysets=true);
  QAbstractButton*  addCheckButton(const bhbkey_t& key, int startsfrom, const QString& text, unsigned short value, unsigned short* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QAbstractButton* =NULL, bool applysets=true);
  QAbstractButton*  addCheckButton(const bhbkey_t& key, int startsfrom, const QString& text, short value, short* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QAbstractButton* =NULL, bool applysets=true);
  
  /// CheckBoxes
  QAbstractButton*  addCheckBox(const bhbkey_t& key, const QString &text, bool value, bool* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QAbstractButton* =NULL, bool applysets=true);
  QAbstractButton*  addCheckBox(const bhbkey_t& key, int startsfrom, const QString &text, unsigned int value, unsigned int* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QAbstractButton* =NULL, bool applysets=true);
  QAbstractButton*  addCheckBox(const bhbkey_t& key, int startsfrom, const QString &text, int value, int* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QAbstractButton* =NULL, bool applysets=true);
  QAbstractButton*  addCheckBox(const bhbkey_t& key, int startsfrom, const QString &text, unsigned short value, unsigned short* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QAbstractButton* =NULL, bool applysets=true);
  QAbstractButton*  addCheckBox(const bhbkey_t& key, int startsfrom, const QString &text, short value, short* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QAbstractButton* =NULL, bool applysets=true); 
  
  /// SpinBoxes
  QSpinBox*         addSpinBox(const bhbkey_t& key, unsigned int value, unsigned int* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QSpinBox* =NULL, bool applysets=true);
  QSpinBox*         addSpinBox(const bhbkey_t& key, int value, int* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QSpinBox* =NULL, bool applysets=true);
  QSpinBox*         addSpinBox(const bhbkey_t& key, unsigned short value, unsigned short* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QSpinBox* =NULL, bool applysets=true);
  QSpinBox*         addSpinBox(const bhbkey_t& key, short value, short* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QSpinBox* =NULL, bool applysets=true);
  QSpinBox*         addSpinBox(const bhbkey_t& key, unsigned int value, unsigned int* pvalue, unsigned int range_min, unsigned int range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QSpinBox* =NULL, bool applysets=true);
  QSpinBox*         addSpinBox(const bhbkey_t& key, int value, int* pvalue, int range_min, int range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QSpinBox* =NULL, bool applysets=true);
  QSpinBox*         addSpinBox(const bhbkey_t& key, unsigned short value, unsigned short* pvalue, unsigned short range_min, unsigned short range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QSpinBox* =NULL, bool applysets=true);
  QSpinBox*         addSpinBox(const bhbkey_t& key, short value, short* pvalue, short range_min, short range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QSpinBox* =NULL, bool applysets=true);
  
  /// --//-- floating     .. set precision to 0 for autocalc precision by min,max, defaultvalue
  ///                     .. singlesteporder 0-1.0, 1-0.1, 2-0.01, 3-0.001, 4-0.0001
  QDoubleSpinBox*   addSpinBox(const bhbkey_t& key, float value, float* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true, int precision=1, int singlesteporder=1);
  QDoubleSpinBox*   addSpinBox(const bhbkey_t& key, double value, double* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true, int precision=1, int singlesteporder=1);
  QDoubleSpinBox*   addSpinBox(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true, int precision=1, int singlesteporder=1);
  QDoubleSpinBox*   addSpinBox(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true, int precision=1, int singlesteporder=1);
  /// --//-- but P is for Precision ^^      first digit is for precision (A=auto); second digit is for singlesteporder
  QDoubleSpinBox*   addSpinBoxPA(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxPA(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxPA1(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxPA1(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxPA2(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxPA2(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP1(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP1(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP11(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP11(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP12(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP12(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP2(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP2(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP21(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP21(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP22(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP22(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP3(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP3(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP32(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP32(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP33(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP33(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP4(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP4(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP42(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP42(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP43(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP43(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP5(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP5(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP53(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP53(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP54(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP54(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  
  
  /// text edit
  QLineEdit*        addEdit(const bhbkey_t& key, QString value, QString *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QLineEdit* =NULL);
  QLineEdit*        addEditIP(const bhbkey_t& key, QString value, QString *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QLineEdit* =NULL);
  QLineEdit*        addEditHex(const bhbkey_t& key, unsigned int value, unsigned int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QLineEdit* =NULL, bool applysets=true);
  QLineEdit*        addEdit(const bhbkey_t& key, const char* value, char* pvalue=NULL, int maxlen=256, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QLineEdit* result =NULL);
  
  /// FLOATINGS
  QLineEdit*        addEdit(const bhbkey_t& key, float value, float *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QLineEdit* =NULL, bool applysets=true);
  QLineEdit*        addEditUFloat(const bhbkey_t& key, float value, float *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QLineEdit* =NULL, bool applysets=true);
  QLineEdit*        addEdit(const bhbkey_t& key, double value, double *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QLineEdit* =NULL, bool applysets=true);
  QLineEdit*        addEditUDouble(const bhbkey_t& key, double value, double *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QLineEdit* =NULL, bool applysets=true);
  
  /// INTEGRALS
  QLineEdit*        addEdit(const bhbkey_t& key, unsigned int value, unsigned int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QLineEdit* =NULL, bool applysets=true);
  QLineEdit*        addEdit(const bhbkey_t& key, int value, int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QLineEdit* =NULL, bool applysets=true);
  QLineEdit*        addEdit(const bhbkey_t& key, unsigned short value, unsigned short *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QLineEdit* =NULL, bool applysets=true);
  QLineEdit*        addEdit(const bhbkey_t& key, short value, short *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QLineEdit* =NULL, bool applysets=true);
  
  /// Slider
  QAbstractSlider*  addSlider(const bhbkey_t& key, bool horizontal, unsigned int value, unsigned int *pvalue=NULL, unsigned int minvalue=0, unsigned int maxvalue=100, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QAbstractSlider* =NULL, bool applysets=true);
  QAbstractSlider*  addSlider(const bhbkey_t& key, bool horizontal, int value, int *pvalue=NULL, int minvalue=0, int maxvalue=100, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QAbstractSlider* =NULL, bool applysets=true);
  QAbstractSlider*  addSlider(const bhbkey_t& key, bool horizontal, unsigned short value, unsigned short* pvalue=NULL, unsigned short minvalue=0, unsigned short maxvalue=100, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QAbstractSlider* =NULL, bool applysets=true);
  QAbstractSlider*  addSlider(const bhbkey_t& key, bool horizontal, short value, short* pvalue=NULL, short minvalue=0, short maxvalue=100, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QAbstractSlider* =NULL, bool applysets=true);
  QAbstractSlider*  addSlider(const bhbkey_t& key, bool horizontal, float value, float* pvalue=NULL, float minvalue=0.0f, float maxvalue=1.0f, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QAbstractSlider* =NULL, bool applysets=true, int precision=2);
  QAbstractSlider*  addSlider(const bhbkey_t& key, bool horizontal, double value, double* pvalue=NULL, double minvalue=0.0, double maxvalue=1.0, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QAbstractSlider* =NULL, bool applysets=true, int precision=2);
  
  /// ComboBox
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, const QStringList& items, unsigned int value, unsigned int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QComboBox* =NULL, bool applysets=true);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, const QStringList& items, int value, int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QComboBox* =NULL, bool applysets=true);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, const QStringList& items, unsigned short value, unsigned short *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QComboBox* =NULL, bool applysets=true);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, const QStringList& items, short value, short *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QComboBox* =NULL, bool applysets=true);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned int value, unsigned int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QComboBox* =NULL, bool applysets=true);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], int value, int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QComboBox* =NULL, bool applysets=true);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned short value, unsigned short *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QComboBox* =NULL, bool applysets=true);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], short value, short *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QComboBox* =NULL, bool applysets=true);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, QComboBox*, unsigned int value, unsigned int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, QComboBox*, int value, int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, QComboBox*, unsigned short value, unsigned short *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, QComboBox*, short value, short *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr);
  
  /// Groups
  QBGset            addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList& names, unsigned int value, unsigned int* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr);
  QBGset            addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList& names, int value, int* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr);
  QBGset            addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList& names, unsigned short value, unsigned short* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr);
  QBGset            addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList& names, short value, short* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr);
  QBGset            addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned int value, unsigned int* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr);
  QBGset            addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], int value, int* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr);
  QBGset            addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned short value, unsigned short* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr);
  QBGset            addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], short value, short* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr);

  QBGset            addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList& names, unsigned int value, unsigned int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonGroup* =NULL);
  QBGset            addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList& names, int value, int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonGroup* =NULL);
  QBGset            addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList& names, unsigned short value, unsigned short *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonGroup* =NULL);
  QBGset            addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList& names, short value, short *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonGroup* =NULL);
  QBGset            addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned int value, unsigned int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonGroup* =NULL);
  QBGset            addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], int value, int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonGroup* =NULL);
  QBGset            addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned short value, unsigned short *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonGroup* =NULL);
  QBGset            addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], short value, short *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonGroup* =NULL);
  /// startsfrom = off value, buttons enumerated from 0.., independent of startsfrom
  QBGset            addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, const QStringList& names, unsigned int value, unsigned int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonGroup* =NULL);
  QBGset            addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, const QStringList& names, int value, int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonGroup* =NULL);
  QBGset            addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, const QStringList& names, unsigned short value, unsigned short *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonGroup* =NULL);
  QBGset            addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, const QStringList& names, short value, short *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonGroup* =NULL);
  QBGset            addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, unsigned int itemscount, const char* items[], unsigned int value, unsigned int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonGroup* =NULL);
  QBGset            addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, unsigned int itemscount, const char* items[], int value, int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonGroup* =NULL);
  QBGset            addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, unsigned int itemscount, const char* items[], unsigned short value, unsigned short *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonGroup* =NULL);
  QBGset            addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, int offstate, unsigned int itemscount, const char* items[], short value, short *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonGroup* =NULL);
  
  QButtonsBits*     addBitgroupCheckButton(const bhbkey_t& key, unsigned int size, unsigned int value, unsigned int* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonsBits* =NULL, bool applysets=true);
  QButtonsBits*     addBitgroupCheckButton(const bhbkey_t& key, unsigned int size, int value, int* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonsBits* =NULL, bool applysets=true);
  QButtonsBits*     addBitgroupCheckButton(const bhbkey_t& key, unsigned int size, unsigned short value, unsigned short* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonsBits* =NULL, bool applysets=true);
  QButtonsBits*     addBitgroupCheckButton(const bhbkey_t& key, unsigned int size, short value, short* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonsBits* =NULL, bool applysets=true);
  QButtonsBits*     addBitgroupCheckBox(const bhbkey_t& key, unsigned int size, unsigned int value, unsigned int* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonsBits* =NULL, bool applysets=true);
  QButtonsBits*     addBitgroupCheckBox(const bhbkey_t& key, unsigned int size, int value, int* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonsBits* =NULL, bool applysets=true);
  QButtonsBits*     addBitgroupCheckBox(const bhbkey_t& key, unsigned int size, unsigned short value, unsigned short* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonsBits* =NULL, bool applysets=true);
  QButtonsBits*     addBitgroupCheckBox(const bhbkey_t& key, unsigned int size, short value, short* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonsBits* =NULL, bool applysets=true);
  QButtonsBits*     addBitgroupRadio(const bhbkey_t& key, unsigned int size, unsigned int value, unsigned int* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonsBits* =NULL, bool applysets=true);
  QButtonsBits*     addBitgroupRadio(const bhbkey_t& key, unsigned int size, int value, int* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonsBits* =NULL, bool applysets=true);
  QButtonsBits*     addBitgroupRadio(const bhbkey_t& key, unsigned int size, unsigned short value, unsigned short* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonsBits* =NULL, bool applysets=true);
  QButtonsBits*     addBitgroupRadio(const bhbkey_t& key, unsigned int size, short value, short* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QButtonsBits* =NULL, bool applysets=true);
  
//  QListWidget*      addListWidget(const bhbkey_t& key, const QStringList& items, unsigned int index, unsigned int *pindex=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QListWidget* =NULL, bool applysets=true);
  QTabBar*          addTabBar(const bhbkey_t& key, int startsfrom, const QStringList& names, unsigned int value, unsigned int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QTabBar* =NULL, bool applysets=true);
  QTabBar*          addTabBar(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned int value, unsigned int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QTabBar* =NULL, bool applysets=true);
  QTabWidget*       connectTabWidget(QTabWidget*, const bhbkey_t& key, unsigned int value, unsigned int *pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr);
  
  QSplitter*        connectSplitter(QSplitter*, const bhbkey_t& key, IBSFeedback* feedback=nullptr);
public:
  QxCortages*        addCortages(const bhbkey_t& key, int maxcount, int min, int max, int def, QVector<int>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL);
  QxCortages*        addCortages(const bhbkey_t& key, int maxcount, float min, float max, float def, QVector<float>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL, int precision=1, int singlesteporder=1);
  QxCortages*        addCortages(const bhbkey_t& key, int maxcount, int min, int max, int def, QVector<vstpack_i_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL);
  QxCortages*        addCortages(const bhbkey_t& key, int maxcount, float min, float max, float def, QVector<vstpack_f_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL, int precision=1, int singlesteporder=1);
  template <int P, int S=0>
  QxCortages*        addCortagesP(const bhbkey_t& key, int maxcount, float min, float max, float def, QVector<float>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* ptr=NULL)
                      { return addCortages(key, maxcount, min, max, def, pvalue, flags, feedback, ptr, P, S); }
  template <int P, int S=0>
  QxCortages*        addCortagesP(const bhbkey_t& key, int maxcount, float min, float max, float def, QVector<vstpack_f_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* ptr=NULL)
                      { return addCortages(key, maxcount, min, max, def, pvalue, flags, feedback, ptr, P, S); }
  QxCortages*        addCortages(const bhbkey_t& key, int mincount, int maxcount, int min, int max, int def, const QVector<int>& value, QVector<int>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL);
  QxCortages*        addCortages(const bhbkey_t& key, int mincount, int maxcount, float min, float max, float def, const QVector<float>& value, QVector<float>* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL, int precision=1, int singlesteporder=1);
  QxCortages*        addCortages(const bhbkey_t& key, int mincount, int maxcount, int min, int max, int def, const QVector<vstpack_i_t>& value, QVector<vstpack_i_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL);
  QxCortages*        addCortages(const bhbkey_t& key, int mincount, int maxcount, float min, float max, float def, const QVector<vstpack_f_t>& value, QVector<vstpack_f_t>* pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL, int precision=1, int singlesteporder=1);
  template <int P, int S=0>
  QxCortages*        addCortagesP(const bhbkey_t& key, int mincount, int maxcount, float min, float max, float def, const QVector<float>& value, QVector<float>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* ptr=NULL)
                      { return addCortages(key, mincount, maxcount, min, max, def, value, pvalue, flags, feedback, ptr, P, S); }
  template <int P, int S=0>
  QxCortages*        addCortagesP(const bhbkey_t& key, int mincount, int maxcount, float min, float max, float def, const QVector<vstpack_f_t>& value, QVector<vstpack_f_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* ptr=NULL)
                      { return addCortages(key, mincount, maxcount, min, max, def, value, pvalue, flags, feedback, ptr, P, S); }
public: 
  QxCortages*        addCortages(const bhbkey_t& key, int maxcount, int min0, int max0, int def0, int min1, int max1, int def1,             QVector<vstpack_ii_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL);
  QxCortages*        addCortages(const bhbkey_t& key, int maxcount, int min0, int max0, int def0, float min1, float max1, float def1,       QVector<vstpack_if_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL, int precision=1, int singlesteporder=1);
  QxCortages*        addCortages(const bhbkey_t& key, int maxcount, float min0, float max0, float def0, int min1, int max1, int def1,       QVector<vstpack_fi_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL, int precision=1, int singlesteporder=1);
  QxCortages*        addCortages(const bhbkey_t& key, int maxcount, float min0, float max0, float def0, float min1, float max1, float def1, QVector<vstpack_ff_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL, int precision1=1, int singlesteporder1=1, int precision2=1, int singlesteporder2=1);
  template <int P, int S=0>
  QxCortages*        addCortagesP(const bhbkey_t& key, int maxcount, int min0, int max0, int def0, float min1, float max1, float def1,   QVector<vstpack_if_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* ptr=NULL)
  { return addCortages(key, maxcount, min0, max0, def0, min1, max1, def1, pvalue, flags, feedback, ptr, P, S); }
  template <int P, int S=0>
  QxCortages*        addCortagesP(const bhbkey_t& key, int maxcount, float min0, float max0, float def0, int min1, int max1, int def1,    QVector<vstpack_fi_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* ptr=NULL)
  { return addCortages(key, maxcount, min0, max0, def0, min1, max1, def1, pvalue, flags, feedback, ptr, P, S); }
  template <int P1, int S1, int P2, int S2>
  QxCortages*        addCortagesP(const bhbkey_t& key, int maxcount, float min0, float max0, float def0, float min1, float max1, float def1, QVector<vstpack_ff_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* ptr=NULL)
  { return addCortages(key, maxcount, min0, max0, def0, min1, max1, def1, pvalue, flags, feedback, ptr, P1, S1, P2, S2); }
  
  QxCortages*        addCortages(const bhbkey_t& key, int mincount, int maxcount, int min0, int max0, int def0, int min1, int max1, int def1,             const QVector<vstpack_ii_t>& value, QVector<vstpack_ii_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL);
  QxCortages*        addCortages(const bhbkey_t& key, int mincount, int maxcount, int min0, int max0, int def0, float min1, float max1, float def1,       const QVector<vstpack_if_t>& value, QVector<vstpack_if_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL, int precision=1, int singlesteporder=1);
  QxCortages*        addCortages(const bhbkey_t& key, int mincount, int maxcount, float min0, float max0, float def0, int min1, int max1, int def1,       const QVector<vstpack_fi_t>& value, QVector<vstpack_fi_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL, int precision=1, int singlesteporder=1);
  QxCortages*        addCortages(const bhbkey_t& key, int mincount, int maxcount, float min0, float max0, float def0, float min1, float max1, float def1, const QVector<vstpack_ff_t>& value, QVector<vstpack_ff_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL, int precision1=1, int singlesteporder1=1, int precision2=1, int singlesteporder2=1);
  template <int P, int S=0>
  QxCortages*        addCortagesP(const bhbkey_t& key, int mincount, int maxcount, int min0, int max0, int def0, float min1, float max1, float def1,      const QVector<vstpack_if_t>& value, QVector<vstpack_if_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* ptr=NULL)
  { return addCortages(key, mincount, maxcount, min0, max0, def0, min1, max1, def1, value, pvalue, flags, feedback, ptr, P, S); }
  template <int P, int S=0>
  QxCortages*        addCortagesP(const bhbkey_t& key, int mincount, int maxcount, float min0, float max0, float def0, int min1, int max1, int def1,      const QVector<vstpack_fi_t>& value, QVector<vstpack_fi_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* ptr=NULL)
  { return addCortages(key, mincount, maxcount, min0, max0, def0, min1, max1, def1, value, pvalue, flags, feedback, ptr, P, S); }
  template <int P1, int S1, int P2, int S2>
  QxCortages*        addCortagesP(const bhbkey_t& key, int mincount, int maxcount, float min0, float max0, float def0, float min1, float max1, float def1, const QVector<vstpack_ff_t>& value, QVector<vstpack_ff_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* ptr=NULL)
  { return addCortages(key, mincount, maxcount, min0, max0, def0, min1, max1, def1, value, pvalue, flags, feedback, ptr, P1, S1, P2, S2); }
public:
  QxCortages*        addCortages(const bhbkey_t& key, int maxcount, int min0, int max0, int def0, int min1, int max1, int def1, int min2, int max2, int def2,             QVector<vstpack_iii_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL);
  QxCortages*        addCortages(const bhbkey_t& key, int maxcount, int min0, int max0, int def0, int min1, int max1, int def1, float min2, float max2, float def2,       QVector<vstpack_iif_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL, int precision=1, int singlesteporder=1);
  QxCortages*        addCortages(const bhbkey_t& key, int maxcount, int min0, int max0, int def0, float min1, float max1, float def1, int min2, int max2, int def2,       QVector<vstpack_ifi_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL, int precision=1, int singlesteporder=1);
  QxCortages*        addCortages(const bhbkey_t& key, int maxcount, int min0, int max0, int def0, float min1, float max1, float def1, float min2, float max2, float def2, QVector<vstpack_iff_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL, int precision=1, int singlesteporder=1, int precision2=1, int singlesteporder2=1);
  QxCortages*        addCortages(const bhbkey_t& key, int maxcount, float min0, float max0, float def0, float min1, float max1, float def1, float min2, float max2, float def2, QVector<vstpack_fff_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL, int precision1=1, int singlesteporder1=1, int precision2=1, int singlesteporder2=1, int precision3=1, int singlesteporder3=1);
  template <int P, int S=0>
  QxCortages*        addCortagesP(const bhbkey_t& key, int maxcount, int min0, int max0, int def0, int min1, int max1, int def1, float min2, float max2, float def2,   QVector<vstpack_iif_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* ptr=NULL)
  { return addCortages(key, maxcount, min0, max0, def0, min1, max1, def1, min2, max2, def2, pvalue, flags, feedback, ptr, P, S); }
  template <int P, int S=0>
  QxCortages*        addCortagesP(const bhbkey_t& key, int maxcount, int min0, int max0, int def0, float min1, float max1, float def1, int min2, int max2, int def2,   QVector<vstpack_ifi_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* ptr=NULL)
  { return addCortages(key, maxcount, min0, max0, def0, min1, max1, def1, min2, max2, def2, pvalue, flags, feedback, ptr, P, S); }
  template <int P1, int S1, int P2, int S2>
  QxCortages*        addCortagesP(const bhbkey_t& key, int maxcount, int min0, int max0, int def0, float min1, float max1, float def1, float min2, float max2, float def2, QVector<vstpack_iff_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* ptr=NULL)
  { return addCortages(key, maxcount, min0, max0, def0, min1, max1, def1, min2, max2, def2, pvalue, flags, feedback, ptr, P1, S1, P2, S2); }
  template <int P1, int S1, int P2, int S2, int P3, int S3>
  QxCortages*        addCortagesP(const bhbkey_t& key, int maxcount, float min0, float max0, float def0, float min1, float max1, float def1, float min2, float max2, float def2, QVector<vstpack_fff_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* ptr=NULL)
  { return addCortages(key, maxcount, min0, max0, def0, min1, max1, def1, min2, max2, def2, pvalue, flags, feedback, ptr, P1, S1, P2, S2, P3, S3); }
  
  QxCortages*        addCortages(const bhbkey_t& key, int mincount, int maxcount, int min0, int max0, int def0, int min1, int max1, int def1, int min2, int max2, int def2,             const QVector<vstpack_iii_t>& value, QVector<vstpack_iii_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL);
  QxCortages*        addCortages(const bhbkey_t& key, int mincount, int maxcount, int min0, int max0, int def0, int min1, int max1, int def1, float min2, float max2, float def2,       const QVector<vstpack_iif_t>& value, QVector<vstpack_iif_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL, int precision=1, int singlesteporder=1);
  QxCortages*        addCortages(const bhbkey_t& key, int mincount, int maxcount, int min0, int max0, int def0, float min1, float max1, float def1, int min2, int max2, int def2,       const QVector<vstpack_ifi_t>& value, QVector<vstpack_ifi_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL, int precision=1, int singlesteporder=1);
  QxCortages*        addCortages(const bhbkey_t& key, int mincount, int maxcount, int min0, int max0, int def0, float min1, float max1, float def1, float min2, float max2, float def2, const QVector<vstpack_iff_t>& value, QVector<vstpack_iff_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL, int precision=1, int singlesteporder=1, int precision2=1, int singlesteporder2=1);
  QxCortages*        addCortages(const bhbkey_t& key, int mincount, int maxcount, float min0, float max0, float def0, float min1, float max1, float def1, float min2, float max2, float def2, const QVector<vstpack_fff_t>& value, QVector<vstpack_fff_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* =NULL, int precision1=1, int singlesteporder1=1, int precision2=1, int singlesteporder2=1, int precision3=1, int singlesteporder3=1);
  
  template <int P, int S=0>
  QxCortages*        addCortagesP(const bhbkey_t& key, int mincount, int maxcount, int min0, int max0, int def0, int min1, int max1, int def1, float min2, float max2, float def2,   const QVector<vstpack_iif_t>& value, QVector<vstpack_iif_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* ptr=NULL)
  { return addCortages(key, mincount, maxcount, min0, max0, def0, min1, max1, def1, min2, max2, def2, value, pvalue, flags, feedback, ptr, P, S); }
  template <int P, int S=0>
  QxCortages*        addCortagesP(const bhbkey_t& key, int mincount, int maxcount, int min0, int max0, int def0, float min1, float max1, float def1, int min2, int max2, int def2,   const QVector<vstpack_ifi_t>& value, QVector<vstpack_ifi_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* ptr=NULL)
  { return addCortages(key, mincount, maxcount, min0, max0, def0, min1, max1, def1, min2, max2, def2, value, pvalue, flags, feedback, ptr, P, S); }
  template <int P1, int S1, int P2, int S2>
  QxCortages*        addCortagesP(const bhbkey_t& key, int mincount, int maxcount, int min0, int max0, int def0, float min1, float max1, float def1, float min2, float max2, float def2, const QVector<vstpack_iff_t>& value, QVector<vstpack_iff_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* ptr=NULL)
  { return addCortages(key, mincount, maxcount, min0, max0, def0, min1, max1, def1, min2, max2, def2, value, pvalue, flags, feedback, ptr, P1, S1, P2, S2); }
  template <int P1, int S1, int P2, int S2, int P3, int S3>
  QxCortages*        addCortagesP(const bhbkey_t& key, int mincount, int maxcount, float min0, float max0, float def0, float min1, float max1, float def1, float min2, float max2, float def2, const QVector<vstpack_fff_t>& value, QVector<vstpack_fff_t>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxCortages* ptr=NULL)
  { return addCortages(key, mincount, maxcount, min0, max0, def0, min1, max1, def1, min2, max2, def2, value, pvalue, flags, feedback, ptr, P1, S1, P2, S2, P3, S3); }
public:
  bool              watch(const bhbkey_t& key, bool value, bool allownativecast=false) const;
  int               watch(const bhbkey_t& key, int value, bool allownativecast=false) const;
  unsigned int      watch(const bhbkey_t& key, unsigned int value, bool allownativecast=false) const;
  short             watch(const bhbkey_t& key, short value, bool allownativecast=false) const;
  unsigned short    watch(const bhbkey_t& key, unsigned short value, bool allownativecast=false) const;
  float             watch(const bhbkey_t& key, float value, bool allownativecast=false) const;
  double            watch(const bhbkey_t& key, double value, bool allownativecast=false) const;
  QString           watch(const bhbkey_t& key, const QString& value, bool allownativecast=false) const;
  QStringList       watch(const bhbkey_t& key, const QStringList& value) const;
  QByteArray        watch(const bhbkey_t& key, const QByteArray& value) const;
  bool              watchBool(const bhbkey_t& key, bool value=false, bool allownativecast=false) const;
  int               watchInt(const bhbkey_t& key, int value=0, bool allownativecast=false) const;
  unsigned int      watchUInt(const bhbkey_t& key, unsigned int value=0, bool allownativecast=false) const;
  short             watchShort(const bhbkey_t& key, short value=0, bool allownativecast=false) const;
  unsigned short    watchUShort(const bhbkey_t& key, unsigned short value=0, bool allownativecast=false) const;
  float             watchFloat(const bhbkey_t& key, float value=0, bool allownativecast=false) const;
  double            watchDouble(const bhbkey_t& key, double value=0, bool allownativecast=false) const;
  QString           watchString(const bhbkey_t& key, const QString& value=QString(), bool allownativecast=false) const;
  QStringList       watchStrings(const bhbkey_t& key, const QStringList& value=QStringList()) const;
  QByteArray        watchBytes(const bhbkey_t& key, const QByteArray& value=QByteArray()) const;
  
  vstpack_i_t       watch(const bhbkey_t& key, const vstpack_i_t& value) const;
  vstpack_f_t       watch(const bhbkey_t& key, const vstpack_f_t& value) const;
  vstpack_ii_t      watch(const bhbkey_t& key, const vstpack_ii_t& value) const;
  vstpack_if_t      watch(const bhbkey_t& key, const vstpack_if_t& value) const;
  vstpack_fi_t      watch(const bhbkey_t& key, const vstpack_fi_t& value) const;
  vstpack_ff_t      watch(const bhbkey_t& key, const vstpack_ff_t& value) const;
  vstpack_iii_t     watch(const bhbkey_t& key, const vstpack_iii_t& value) const;
  vstpack_iif_t     watch(const bhbkey_t& key, const vstpack_iif_t& value) const;
  vstpack_ifi_t     watch(const bhbkey_t& key, const vstpack_ifi_t& value) const;
  vstpack_iff_t     watch(const bhbkey_t& key, const vstpack_iff_t& value) const;
  vstpack_fff_t     watch(const bhbkey_t& key, const vstpack_fff_t& value) const;
  vstpack_iiii_t    watch(const bhbkey_t& key, const vstpack_iiii_t& value) const;
  vstpack_iiif_t    watch(const bhbkey_t& key, const vstpack_iiif_t& value) const;
  vstpack_iiff_t    watch(const bhbkey_t& key, const vstpack_iiff_t& value) const;
  vstpack_ifff_t    watch(const bhbkey_t& key, const vstpack_ifff_t& value) const;
  vstpack_ffii_t    watch(const bhbkey_t& key, const vstpack_ffii_t& value) const;
  vstpack_ffff_t    watch(const bhbkey_t& key, const vstpack_ffff_t& value) const;
  
  void              update(const bhbkey_t& key, bool value, bool call_feedback=false, bool update_pointer=true);
  void              update(const bhbkey_t& key, int value, bool call_feedback=false, bool update_pointer=true);
  void              update(const bhbkey_t& key, unsigned int value, bool call_feedback=false, bool update_pointer=true);
  void              update(const bhbkey_t& key, short value, bool call_feedback=false, bool update_pointer=true);
  void              update(const bhbkey_t& key, unsigned short value, bool call_feedback=false, bool update_pointer=true);
  void              update(const bhbkey_t& key, float value, bool call_feedback=false, bool update_pointer=true);
  void              update(const bhbkey_t& key, double value, bool call_feedback=false, bool update_pointer=true);
  void              update(const bhbkey_t& key, const QString& value, bool call_feedback=false, bool update_pointer=true);
  void              update(const bhbkey_t& key, const QStringList& value, bool call_feedback=false, bool update_pointer=true);
  void              update(const bhbkey_t& key, const QByteArray& value, bool call_feedback=false, bool update_pointer=true);
public:
  bool backtrace(const bhbkey_t& key);
public:
//  bool                      manualUpdate(const bhbkey_t& key, const QVariant& value, bool wdgSet=true); /// write&storeptr&remit; only write in sets if not
//  bool                      manualUpdateIfContains(const bhbkey_t& key, const QVariant& value, bool wdgSet=true); /// write&storeptr&remit if contains key; only write in sets if not
//  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, QObject* parent=NULL); /// not safe!!
  
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, bool value, bool* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, int value, int* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, unsigned int value, unsigned int* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, short value, short* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, unsigned short value, unsigned short* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, float value, float* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, double value, double* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QString& value, QString* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const char* value, QString* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QStringList& value, QStringList* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QByteArray& value, QByteArray* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  
  /// explicit counter-zero creators
  BSBuilderManualUpdater*   addManualUpdaterBool(const bhbkey_t& key, bool value, bool* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdaterInt(const bhbkey_t& key, int value, int* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdaterUInt(const bhbkey_t& key, unsigned int value, unsigned int* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdaterShort(const bhbkey_t& key, short value, short* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdaterUShort(const bhbkey_t& key, unsigned short value, unsigned short* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdaterFloat(const bhbkey_t& key, float value, float* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdaterDouble(const bhbkey_t& key, double value, double* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);

  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const vstpack_i_t& value, vstpack_i_t* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const vstpack_f_t& value, vstpack_f_t* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const vstpack_ii_t& value, vstpack_ii_t* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const vstpack_if_t& value, vstpack_if_t* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const vstpack_fi_t& value, vstpack_fi_t* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const vstpack_ff_t& value, vstpack_ff_t* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const vstpack_iii_t& value, vstpack_iii_t* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const vstpack_iif_t& value, vstpack_iif_t* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const vstpack_ifi_t& value, vstpack_ifi_t* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const vstpack_iff_t& value, vstpack_iff_t* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const vstpack_fff_t& value, vstpack_fff_t* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const vstpack_iiii_t& value, vstpack_iiii_t* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const vstpack_iiif_t& value, vstpack_iiif_t* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const vstpack_iiff_t& value, vstpack_iiff_t* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const vstpack_ifff_t& value, vstpack_ifff_t* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const vstpack_ffii_t& value, vstpack_ffii_t* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const vstpack_ffff_t& value, vstpack_ffff_t* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QVector<vstpack_i_t>& value, QVector<vstpack_i_t>* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QVector<vstpack_f_t>& value, QVector<vstpack_f_t>* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QVector<vstpack_ii_t>& value, QVector<vstpack_ii_t>* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QVector<vstpack_if_t>& value, QVector<vstpack_if_t>* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QVector<vstpack_fi_t>& value, QVector<vstpack_fi_t>* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QVector<vstpack_ff_t>& value, QVector<vstpack_ff_t>* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QVector<vstpack_iii_t>& value, QVector<vstpack_iii_t>* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QVector<vstpack_iif_t>& value, QVector<vstpack_iif_t>* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QVector<vstpack_ifi_t>& value, QVector<vstpack_ifi_t>* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QVector<vstpack_iff_t>& value, QVector<vstpack_iff_t>* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QVector<vstpack_fff_t>& value, QVector<vstpack_fff_t>* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QVector<vstpack_iiii_t>& value, QVector<vstpack_iiii_t>* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QVector<vstpack_iiif_t>& value, QVector<vstpack_iiif_t>* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QVector<vstpack_iiff_t>& value, QVector<vstpack_iiff_t>* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QVector<vstpack_ifff_t>& value, QVector<vstpack_ifff_t>* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QVector<vstpack_ffii_t>& value, QVector<vstpack_ffii_t>* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
  BSBuilderManualUpdater*   addManualUpdater(const bhbkey_t& key, const QVector<vstpack_ffff_t>& value, QVector<vstpack_ffff_t>* pvalue, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QObject* parent=NULL);
public:
  unsigned int              userActivations() const;
signals:
  
  void  sectionLoaded(int);
public slots:
//  void  update_readonlies(); // equal sigidx == 0
//  void  update_readonlies(int sigidx);
  void  dropUserActivations();
  
  void  detachWidgets();
  void  detachNotifications();
  void  detachAll();
private slots:
  void  slt_changedtext(const QString&);
  void  slt_changededit();
  void  slt_changedbool(bool);
  void  slt_changedidx(int);
  void  slt_changedidxucx(int);
  void  slt_changedreslider(int);
  void  slt_changeddouble(double);
  void  slt_changedsplitter(int, int);
  void  slt_updatedcortages_local(int row);
  void  slt_updatedcortages_global();
private:
  void  do_updateView(bhbelem_t *be);
  void  do_updatePointer(bhbelem_t *be);
  void  do_updateFeedback(const bhbkey_t &key, bhbelem_t *be);
private:
  BSBuilderPrivate*   pImpl;
  Q_DISABLE_COPY(BSBuilder)
  Q_DECLARE_PRIVATE_D(pImpl, BSBuilder)
};

class BSBuilderManualUpdater: public QObject
{
  Q_OBJECT
  BSBuilderPrivate*   pImpl;
  bhbkey_t            key;
  bool                upWdg, upRemit;
private:
  BSBuilderManualUpdater(BSBuilderPrivate* bsbp, const bhbkey_t& _key, bool updateWidget, bool doRemit, QObject* parent);
  friend class BSBuilder;
  Q_DISABLE_COPY(BSBuilderManualUpdater)
public:
  bool            watchBool() const;
  int             watchInt() const;
  unsigned int    watchUInt() const;
  short           watchShort() const;
  unsigned short  watchUShort() const;
  float           watchFloat() const;
  double          watchDouble() const;
  QString         watchString() const;
  QStringList     watchStrings() const;
  QByteArray      watchBytes() const;
  
  vstpack_i_t     watchVst_i() const;
  vstpack_f_t     watchVst_f() const;
  vstpack_ii_t    watchVst_ii() const;
  vstpack_if_t    watchVst_if() const;
  vstpack_fi_t    watchVst_fi() const;
  vstpack_ff_t    watchVst_ff() const;
  vstpack_iii_t   watchVst_iii() const;
  vstpack_iif_t   watchVst_iif() const;
  vstpack_ifi_t   watchVst_ifi() const;
  vstpack_iff_t   watchVst_iff() const;
  vstpack_fff_t   watchVst_fff() const;
  vstpack_iiii_t  watchVst_iiii() const;
  vstpack_iiif_t  watchVst_iiif() const;
  vstpack_iiff_t  watchVst_iiff() const;
  vstpack_ifff_t  watchVst_ifff() const;
  vstpack_ffii_t  watchVst_ffii() const;
  vstpack_ffff_t  watchVst_ffff() const;
public slots:
  void            update(bool value, bool call_feedback=false, bool update_pointer=true);
  void            update(int value, bool call_feedback=false, bool update_pointer=true);
  void            update(unsigned int value, bool call_feedback=false, bool update_pointer=true);
  void            update(short value, bool call_feedback=false, bool update_pointer=true);
  void            update(unsigned short value, bool call_feedback=false, bool update_pointer=true);
  void            update(float value, bool call_feedback=false, bool update_pointer=true);
  void            update(double value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QString& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QStringList& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QByteArray& value, bool call_feedback=false, bool update_pointer=true);
  
  void            update(const vstpack_i_t& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const vstpack_f_t& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const vstpack_ii_t& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const vstpack_if_t& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const vstpack_fi_t& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const vstpack_ff_t& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const vstpack_iii_t& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const vstpack_iif_t& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const vstpack_ifi_t& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const vstpack_iff_t& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const vstpack_fff_t& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const vstpack_iiii_t& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const vstpack_iiif_t& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const vstpack_iiff_t& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const vstpack_ifff_t& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const vstpack_ffii_t& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const vstpack_ffff_t& value, bool call_feedback=false, bool update_pointer=true);
  
  void            update(const QVector<vstpack_i_t>& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QVector<vstpack_f_t>& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QVector<vstpack_ii_t>& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QVector<vstpack_if_t>& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QVector<vstpack_fi_t>& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QVector<vstpack_ff_t>& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QVector<vstpack_iii_t>& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QVector<vstpack_iif_t>& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QVector<vstpack_ifi_t>& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QVector<vstpack_iff_t>& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QVector<vstpack_fff_t>& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QVector<vstpack_iiii_t>& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QVector<vstpack_iiif_t>& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QVector<vstpack_iiff_t>& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QVector<vstpack_ifff_t>& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QVector<vstpack_ffii_t>& value, bool call_feedback=false, bool update_pointer=true);
  void            update(const QVector<vstpack_ffff_t>& value, bool call_feedback=false, bool update_pointer=true);
};


class QButtonsBits: public QObject
{
  Q_OBJECT
  QVector<QAbstractButton*>   btns;
  int                         c_bits;
public:
  QButtonsBits(QObject* parent=nullptr);
  void              addButton(QAbstractButton* btn);
  void              clear(bool tryDelete=true);
  QAbstractButton*  button(int idx){ return btns[idx]; }
  unsigned int      count(){ return btns.size(); }
public:
  int               bitset() const { return c_bits; }
  int               value() const { return bitset(); }
  void              setBitset(int);
signals:
  void              valueChanged(int);
public slots:
  void              setValue(int);
private slots:
  void              someClicked(bool v);
};

#endif // BSHASHBUILDER_H
/*
#define _DEF_1F_PAIRS1(P)     QxPairsLS*        addPairsLS_P##P(const bhbkey_t& key, int maxpairs, int min0, int max0, float min1, float max1, QVector<QPair<int,float>>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxPairsLS* ptr=NULL){ return addPairsLS(key, maxpairs, min0, max0, min1, max1, pvalue, flags, sigidx, ptr, P, 0); } \
                              QxPairsLS*        addPairsLS_P##P(const bhbkey_t& key, int maxpairs, float min0, float max0, int min1, int max1, QVector<QPair<float,int>>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxPairsLS* ptr=NULL){ return addPairsLS(key, maxpairs, min0, max0, min1, max1, pvalue, flags, sigidx, ptr, P, 0); }
#define _DEF_1F_PAIRS2(P, S)  QxPairsLS*        addPairsLS_P##P##S(const bhbkey_t& key, int maxpairs, int min0, int max0, float min1, float max1, QVector<QPair<int,float>>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxPairsLS* ptr=NULL){ return addPairsLS(key, maxpairs, min0, max0, min1, max1, pvalue, flags, sigidx, ptr, P, S); } \
                              QxPairsLS*        addPairsLS_P##P##S(const bhbkey_t& key, int maxpairs, float min0, float max0, int min1, int max1, QVector<QPair<float,int>>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxPairsLS* ptr=NULL){ return addPairsLS(key, maxpairs, min0, max0, min1, max1, pvalue, flags, sigidx, ptr, P, S); }
#define _DEF_2F_PAIRS1(P1, P2)          QxPairsLS*        addPairsLS_P##P1##P##P2(const bhbkey_t& key, int maxpairs, float min0, float max0, float min1, float max1, QVector<QPair<float,float>>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxPairsLS* ptr=NULL){ return addPairsLS(key, maxpairs, min0, max0, min1, max1, pvalue, flags, sigidx, ptr, P1, 0, P2, 0); }
#define _DEF_2F_PAIRS2(P1, S1, P2, S2)  QxPairsLS*        addPairsLS_P##P1##S1##P##P2##S2(const bhbkey_t& key, int maxpairs, float min0, float max0, float min1, float max1, QVector<QPair<float,float>>*  pvalue=NULL, int flags=BSB_NOFLAGS, IBSFeedback* feedback=nullptr, QxPairsLS* ptr=NULL){ return addPairsLS(key, maxpairs, min0, max0, min1, max1, pvalue, flags, sigidx, ptr, P1, S1, P2, S2); }
//  _DEF_1F_PAIRS1(1) _DEF_1F_PAIRS2(1, 1) _DEF_1F_PAIRS2(1, 2)       _DEF_2F_PAIRS1(1, 2)  _DEF_2F_PAIRS1(2, 1)  _DEF_2F_PAIRS1(1, 3)  _DEF_2F_PAIRS1(3, 1)  _DEF_2F_PAIRS1(2, 3)  _DEF_2F_PAIRS1(3, 2)
//  _DEF_1F_PAIRS1(2) _DEF_1F_PAIRS2(2, 1) _DEF_1F_PAIRS2(2, 2)       _DEF_2F_PAIRS2(1,1,2,1) _DEF_2F_PAIRS2(1,1,2,2) _DEF_2F_PAIRS2(2,1,1,1) _DEF_2F_PAIRS2(2,2,1,1) _DEF_2F_PAIRS2(2,1,2,1) _DEF_2F_PAIRS2(2,2,2,2)
//  _DEF_1F_PAIRS1(3) _DEF_1F_PAIRS2(3, 2) _DEF_1F_PAIRS2(3, 3)       _DEF_2F_PAIRS2(1,1,3,2) _DEF_2F_PAIRS2(1,1,3,3) _DEF_2F_PAIRS2(2,1,3,2) _DEF_2F_PAIRS2(2,2,3,3)
//  _DEF_1F_PAIRS1(4) _DEF_1F_PAIRS2(4, 2) _DEF_1F_PAIRS2(4, 3)       _DEF_2F_PAIRS2(3,2,1,1) _DEF_2F_PAIRS2(3,3,1,1) _DEF_2F_PAIRS2(3,2,2,1) _DEF_2F_PAIRS2(3,3,2,2)
//  _DEF_1F_PAIRS1(5) _DEF_1F_PAIRS2(5, 3) _DEF_1F_PAIRS2(5, 4)
*/
