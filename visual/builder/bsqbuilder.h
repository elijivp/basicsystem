#ifndef BSHASHBUILDER_H
#define BSHASHBUILDER_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QPoint>
#include <QSize>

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

class IBSFeedback
{
public:
  virtual ~IBSFeedback(){}
  virtual void    block(bool){}
  virtual bool    blocked() const { return false; }
  virtual void    onValueUpdate(const bhbkey_t&)=0;
};

#include "bsqfeedback.h"


struct bhbelem_t;
class BSBuilderManualUpdater;

enum BSB_FLAGS {  BSB_NOFLAGS   =0,
                  BSB_PTRLOCAL      =0x1,
                  BSB_DONTPRESELECT =0x2,
                  BSB_GOTODEFAULT   =0x4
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
  enum  { READ_LAST=-1  };
  bool              setSettings(QString fname, QString prefix, QString firstGroup, BS_WRITEMODE, int section_to_read=READ_LAST, bool directwrite=false);  // own file. if bswritemode == WRITE_OFF, only read is available
  bool              setSettingsNoLoad(QString fname, QString prefix, QString firstGroup, BS_WRITEMODE, bool directwrite=false);  // own file. if bswritemode == WRITE_OFF, only read is available
  bool              setSettings(QSettings*, QString prefix, QString firstGroup, BS_WRITEMODE, int section_to_read=READ_LAST, bool directwrite=false);
  bool              setSettingsNoLoad(QSettings*, QString prefix, QString firstGroup, BS_WRITEMODE, bool directwrite=false);
//  bool              setSettings(const BSBuilder* cpy, bool autoread, BS_WRITEMODE, bool directwrite=false);
  QSettings*        detachSettings();
  
  int               settingsSectionsCount() const;        // -1 if settings not specified
  int               settingsSectionCurrent() const; // -1 if settings not specified
  const QString&    settingsSectionPrefix() const;
  void              settingsSectionsReview();
  QStringList       settingsSectionsNames();
  int               settingsSectionIndex(QString groupname);  //  -1 if not found
public slots:
  bool              settingsLoadLast(bool restorewdgs=true);
  bool              settingsLoad(QString groupname, bool restorewdgs=true);
  bool              settingsLoad(int section_index, bool restorewdgs=true);
  bool              settingsWStore();               // -1 if settings not specified
  bool              settingsWStoreNew(QString groupname);  // Place "" for numerable group name
  int               settingsRemove(QString groupname);
  int               settingsRemove(int section_index);    // returns current section
  void              settingsClearAll();
public:
  QString           settingsRepresent(int section);
  QStringList       settingsRepresent();
public:
  bool              hasValue(const bhbkey_t& key) const;
  QVariant          getValue(const bhbkey_t& key) const;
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
  QAbstractButton*  addButton(const bhbkey_t& key, const QString& text, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QAbstractButton* =NULL, bool applysets=true);
  QAbstractButton*  addCheckButton(const bhbkey_t& key, const QString& text, bool value, bool *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QAbstractButton* =NULL, bool applysets=true);
  QAbstractButton*  addCheckButton(const bhbkey_t& key, int startsfrom, const QString& text, unsigned int  value, unsigned int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QAbstractButton* =NULL, bool applysets=true);
  QAbstractButton*  addCheckButton(const bhbkey_t& key, int startsfrom, const QString& text, int  value, int* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QAbstractButton* =NULL, bool applysets=true);
  QAbstractButton*  addCheckButton(const bhbkey_t& key, int startsfrom, const QString& text, unsigned short value, unsigned short* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QAbstractButton* =NULL, bool applysets=true);
  QAbstractButton*  addCheckButton(const bhbkey_t& key, int startsfrom, const QString& text, short value, short* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QAbstractButton* =NULL, bool applysets=true);
  
  /// CheckBoxes
  QAbstractButton*  addCheckBox(const bhbkey_t& key, const QString &text, bool value, bool* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QAbstractButton* =NULL, bool applysets=true);
  QAbstractButton*  addCheckBox(const bhbkey_t& key, int startsfrom, const QString &text, unsigned int value, unsigned int* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QAbstractButton* =NULL, bool applysets=true);
  QAbstractButton*  addCheckBox(const bhbkey_t& key, int startsfrom, const QString &text, int value, int* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QAbstractButton* =NULL, bool applysets=true);
  QAbstractButton*  addCheckBox(const bhbkey_t& key, int startsfrom, const QString &text, unsigned short value, unsigned short* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QAbstractButton* =NULL, bool applysets=true);
  QAbstractButton*  addCheckBox(const bhbkey_t& key, int startsfrom, const QString &text, short value, short* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QAbstractButton* =NULL, bool applysets=true);
  
  /// SpinBoxes
  QSpinBox*         addSpinBox(const bhbkey_t& key, unsigned int value, unsigned int* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QSpinBox* =NULL, bool applysets=true);
  QSpinBox*         addSpinBox(const bhbkey_t& key, int value, int* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QSpinBox* =NULL, bool applysets=true);
  QSpinBox*         addSpinBox(const bhbkey_t& key, unsigned short value, unsigned short* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QSpinBox* =NULL, bool applysets=true);
  QSpinBox*         addSpinBox(const bhbkey_t& key, short value, short* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QSpinBox* =NULL, bool applysets=true);
  QSpinBox*         addSpinBox(const bhbkey_t& key, unsigned int value, unsigned int* pvalue, unsigned int range_min, unsigned int range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QSpinBox* =NULL, bool applysets=true);
  QSpinBox*         addSpinBox(const bhbkey_t& key, int value, int* pvalue, int range_min, int range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QSpinBox* =NULL, bool applysets=true);
  QSpinBox*         addSpinBox(const bhbkey_t& key, unsigned short value, unsigned short* pvalue, unsigned short range_min, unsigned short range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QSpinBox* =NULL, bool applysets=true);
  QSpinBox*         addSpinBox(const bhbkey_t& key, short value, short* pvalue, short range_min, short range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QSpinBox* =NULL, bool applysets=true);
  
  /// --//-- floating     .. set precision to 0 for autocalc precision by min,max, defaultvalue
  ///                     .. singlesteporder 0-1.0, 1-0.1, 2-0.01, 3-0.001, 4-0.0001
  QDoubleSpinBox*   addSpinBox(const bhbkey_t& key, float value, float* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true, int precision=1, int singlesteporder=1);
  QDoubleSpinBox*   addSpinBox(const bhbkey_t& key, double value, double* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true, int precision=1, int singlesteporder=1);
  QDoubleSpinBox*   addSpinBox(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true, int precision=1, int singlesteporder=1);
  QDoubleSpinBox*   addSpinBox(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true, int precision=1, int singlesteporder=1);
  /// --//-- but P is for Precision ^^      first digit is for precision (A=auto); second digit is for singlesteporder
  QDoubleSpinBox*   addSpinBoxPA(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxPA(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxPA1(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxPA1(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxPA2(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxPA2(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP1(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP1(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP11(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP11(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP12(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP12(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP2(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP2(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP21(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP21(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP22(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP22(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP3(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP3(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP32(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP32(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP33(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP33(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP4(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP4(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP42(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP42(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP43(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP43(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP5(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP5(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP53(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP53(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP54(const bhbkey_t& key, float value, float* pvalue, float range_min, float range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  QDoubleSpinBox*   addSpinBoxP54(const bhbkey_t& key, double value, double* pvalue, double range_min, double range_max, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QDoubleSpinBox* =NULL, bool applysets=true);
  
  
  /// text edit
  QLineEdit*        addEdit(const bhbkey_t& key, QString value, QString *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QLineEdit* =NULL);
  QLineEdit*        addEditIP(const bhbkey_t& key, QString value, QString *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QLineEdit* =NULL);
  QLineEdit*        addEditHex(const bhbkey_t& key, int value, int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QLineEdit* =NULL, bool applysets=true);
  QLineEdit*        addEdit(const bhbkey_t& key, const char* value, char* pvalue=NULL, int maxlen=256, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QLineEdit* result =NULL);
  
  /// FLOATINGS
  QLineEdit*        addEdit(const bhbkey_t& key, float value, float *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QLineEdit* =NULL, bool applysets=true);
  QLineEdit*        addEditUFloat(const bhbkey_t& key, float value, float *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QLineEdit* =NULL, bool applysets=true);
  QLineEdit*        addEdit(const bhbkey_t& key, double value, double *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QLineEdit* =NULL, bool applysets=true);
  QLineEdit*        addEditUDouble(const bhbkey_t& key, double value, double *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QLineEdit* =NULL, bool applysets=true);
  
  /// INTEGRALS
  QLineEdit*        addEdit(const bhbkey_t& key, unsigned int value, unsigned int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QLineEdit* =NULL, bool applysets=true);
  QLineEdit*        addEdit(const bhbkey_t& key, int value, int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QLineEdit* =NULL, bool applysets=true);
  QLineEdit*        addEdit(const bhbkey_t& key, unsigned short value, unsigned short *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QLineEdit* =NULL, bool applysets=true);
  QLineEdit*        addEdit(const bhbkey_t& key, short value, short *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QLineEdit* =NULL, bool applysets=true);
  
  /// Slider
  QAbstractSlider*  addSlider(const bhbkey_t& key, bool horizontal, unsigned int value, unsigned int *pvalue=NULL, unsigned int minvalue=0, unsigned int maxvalue=100, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QAbstractSlider* =NULL, bool applysets=true);
  QAbstractSlider*  addSlider(const bhbkey_t& key, bool horizontal, int value, int *pvalue=NULL, int minvalue=0, int maxvalue=100, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QAbstractSlider* =NULL, bool applysets=true);
  QAbstractSlider*  addSlider(const bhbkey_t& key, bool horizontal, unsigned short value, unsigned short* pvalue=NULL, unsigned short minvalue=0, unsigned short maxvalue=100, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QAbstractSlider* =NULL, bool applysets=true);
  QAbstractSlider*  addSlider(const bhbkey_t& key, bool horizontal, short value, short* pvalue=NULL, short minvalue=0, short maxvalue=100, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QAbstractSlider* =NULL, bool applysets=true);
  QAbstractSlider*  addSlider(const bhbkey_t& key, bool horizontal, float value, float* pvalue=NULL, float minvalue=0.0f, float maxvalue=1.0f, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QAbstractSlider* =NULL, bool applysets=true, int precision=2);
  QAbstractSlider*  addSlider(const bhbkey_t& key, bool horizontal, double value, double* pvalue=NULL, double minvalue=0.0, double maxvalue=1.0, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QAbstractSlider* =NULL, bool applysets=true, int precision=2);
  
  /// ComboBox
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, const QStringList& items, unsigned int value, unsigned int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QComboBox* =NULL, bool applysets=true);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, const QStringList& items, int value, int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QComboBox* =NULL, bool applysets=true);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, const QStringList& items, unsigned short value, unsigned short *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QComboBox* =NULL, bool applysets=true);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, const QStringList& items, short value, short *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QComboBox* =NULL, bool applysets=true);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned int value, unsigned int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QComboBox* =NULL, bool applysets=true);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], int value, int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QComboBox* =NULL, bool applysets=true);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned short value, unsigned short *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QComboBox* =NULL, bool applysets=true);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], short value, short *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QComboBox* =NULL, bool applysets=true);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, QComboBox*, unsigned int value, unsigned int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, QComboBox*, int value, int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, QComboBox*, unsigned short value, unsigned short *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr);
  QComboBox*        addComboBox(const bhbkey_t& key, int startsfrom, QComboBox*, short value, short *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr);
  
  /// Groups
//  QButtonGroup*     addRadioGroup(const bhbkey_t& key, int value, int *pvalue, int bs_action, int sigidx, int count, ...);
  QButtonGroup*     addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList& names, unsigned int value, unsigned int* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr);
  QButtonGroup*     addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList& names, int value, int* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr);
  QButtonGroup*     addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList& names, unsigned short value, unsigned short* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr);
  QButtonGroup*     addRadioGroup(const bhbkey_t& key, int startsfrom, const QStringList& names, short value, short* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr);
  QButtonGroup*     addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned int value, unsigned int* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr);
  QButtonGroup*     addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], int value, int* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr);
  QButtonGroup*     addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned short value, unsigned short* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr);
  QButtonGroup*     addRadioGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], short value, short* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr);

  QButtonGroup*     addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList& names, unsigned int value, unsigned int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QButtonGroup* =NULL);
  QButtonGroup*     addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList& names, int value, int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QButtonGroup* =NULL);
  QButtonGroup*     addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList& names, unsigned short value, unsigned short *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QButtonGroup* =NULL);
  QButtonGroup*     addButtonGroup(const bhbkey_t& key, int startsfrom, const QStringList& names, short value, short *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QButtonGroup* =NULL);
  QButtonGroup*     addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned int value, unsigned int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QButtonGroup* =NULL);
  QButtonGroup*     addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], int value, int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QButtonGroup* =NULL);
  QButtonGroup*     addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned short value, unsigned short *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QButtonGroup* =NULL);
  QButtonGroup*     addButtonGroup(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], short value, short *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QButtonGroup* =NULL);
  /// startsfrom = off value, buttons enumerated from 0.., independent of startsfrom
  QButtonGroup*     addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, const QStringList& names, unsigned int value, unsigned int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QButtonGroup* =NULL);
  QButtonGroup*     addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, const QStringList& names, int value, int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QButtonGroup* =NULL);
  QButtonGroup*     addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, const QStringList& names, unsigned short value, unsigned short *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QButtonGroup* =NULL);
  QButtonGroup*     addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, const QStringList& names, short value, short *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QButtonGroup* =NULL);
  QButtonGroup*     addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned int value, unsigned int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QButtonGroup* =NULL);
  QButtonGroup*     addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], int value, int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QButtonGroup* =NULL);
  QButtonGroup*     addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned short value, unsigned short *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QButtonGroup* =NULL);
  QButtonGroup*     addButtonGroupWithOffstate(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], short value, short *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QButtonGroup* =NULL);
  
//  QListWidget*      addListWidget(const bhbkey_t& key, const QStringList& items, unsigned int index, unsigned int *pindex=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QListWidget* =NULL, bool applysets=true);
  QTabBar*          addTabBar(const bhbkey_t& key, int startsfrom, const QStringList& names, unsigned int value, unsigned int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QTabBar* =NULL, bool applysets=true);
  QTabBar*          addTabBar(const bhbkey_t& key, int startsfrom, unsigned int itemscount, const char* items[], unsigned int value, unsigned int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QTabBar* =NULL, bool applysets=true);
  QTabWidget*       connectTabWidget(QTabWidget*, const bhbkey_t& key, unsigned int value, unsigned int *pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr);
  
  QSplitter*        connectSplitter(QSplitter*, const bhbkey_t& key, IBSFeedback* sigup=nullptr);
public:
  QxSinglesLS*        addSinglesLS(const bhbkey_t& key, int maxpairs, int min, int max, QVector<int>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxSinglesLS* =NULL);
  QxSinglesLS*        addSinglesLS(const bhbkey_t& key, int maxpairs, float min, float max, QVector<float>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxSinglesLS* =NULL, int precision=1, int singlesteporder=1);
  template <int P, int S=0>
  QxSinglesLS*        addSinglesLSP(const bhbkey_t& key, int maxpairs, float min, float max, QVector<float>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxSinglesLS* ptr=NULL)
  { return addSinglesLS(key, maxpairs, min, max, pvalue, bs_action, sigup, ptr, P, S); }

  QxSinglesLS*        addSinglesLS(const bhbkey_t& key, int minpairs, int maxpairs, int min, int max, QVector<int> value, QVector<int>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxSinglesLS* =NULL);
  QxSinglesLS*        addSinglesLS(const bhbkey_t& key, int minpairs, int maxpairs, float min, float max, QVector<float> value, QVector<float>* pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxSinglesLS* =NULL, int precision=1, int singlesteporder=1);
  template <int P, int S=0>
  QxSinglesLS*        addSinglesLSP(const bhbkey_t& key, int minpairs, int maxpairs, float min, float max, QVector<float> value, QVector<float>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxSinglesLS* ptr=NULL)
  { return addSinglesLS(key, minpairs, maxpairs, min, max, value, pvalue, bs_action, sigup, ptr, P, S); }
public: 
  QxPairsLV*        addPairsLV(const bhbkey_t& key, int maxpairs, int min0, int max0, int min1, int max1, QVector<QPair<int,int>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLV* =NULL);
  QxPairsLV*        addPairsLV(const bhbkey_t& key, int maxpairs, int min0, int max0, float min1, float max1, QVector<QPair<int,float>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLV* =NULL);
  QxPairsLV*        addPairsLV(const bhbkey_t& key, int maxpairs, float min0, float max0, int min1, int max1, QVector<QPair<float,int>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLV* =NULL);
  QxPairsLV*        addPairsLV(const bhbkey_t& key, int maxpairs, float min0, float max0, float min1, float max1, QVector<QPair<float, float>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLV* =NULL);
  
  QxPairsLV*        addPairsLV(const bhbkey_t& key, int minpairs, int maxpairs, int min0, int max0, int min1, int max1, QVector<QPair<int,int>> value, QVector<QPair<int,int>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLV* =NULL);
  QxPairsLV*        addPairsLV(const bhbkey_t& key, int minpairs, int maxpairs, int min0, int max0, float min1, float max1, QVector<QPair<int,float>> value, QVector<QPair<int,float>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLV* =NULL);
  QxPairsLV*        addPairsLV(const bhbkey_t& key, int minpairs, int maxpairs, float min0, float max0, int min1, int max1, QVector<QPair<float,int>> value, QVector<QPair<float,int>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLV* =NULL);
  QxPairsLV*        addPairsLV(const bhbkey_t& key, int minpairs, int maxpairs, float min0, float max0, float min1, float max1, QVector<QPair<float, float>> value, QVector<QPair<float, float>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLV* =NULL);
  
  QxPairsLS*        addPairsLS(const bhbkey_t& key, int maxpairs, int min0, int max0, int min1, int max1, QVector<QPair<int,int>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* =NULL);
  QxPairsLS*        addPairsLS(const bhbkey_t& key, int maxpairs, int min0, int max0, float min1, float max1, QVector<QPair<int,float>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* =NULL, int precision=1, int singlesteporder=1);
  QxPairsLS*        addPairsLS(const bhbkey_t& key, int maxpairs, float min0, float max0, int min1, int max1, QVector<QPair<float,int>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* =NULL, int precision=1, int singlesteporder=1);
  QxPairsLS*        addPairsLS(const bhbkey_t& key, int maxpairs, float min0, float max0, float min1, float max1, QVector<QPair<float, float>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* =NULL, int precision1=1, int singlesteporder1=1, int precision2=1, int singlesteporder2=1);
  template <int P, int S=0>
  QxPairsLS*        addPairsLSP(const bhbkey_t& key, int maxpairs, int min0, int max0, float min1, float max1, QVector<QPair<int,float>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* ptr=NULL)
  { return addPairsLS(key, maxpairs, min0, max0, min1, max1, pvalue, bs_action, sigup, ptr, P, S); }
  template <int P, int S=0>
  QxPairsLS*        addPairsLSP(const bhbkey_t& key, int maxpairs, float min0, float max0, int min1, int max1, QVector<QPair<float,int>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* ptr=NULL)
  { return addPairsLS(key, maxpairs, min0, max0, min1, max1, pvalue, bs_action, sigup, ptr, P, S); }
  template <int P1, int S1, int P2, int S2>
  QxPairsLS*        addPairsLSP(const bhbkey_t& key, int maxpairs, float min0, float max0, float min1, float max1, QVector<QPair<float,float>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* ptr=NULL)
  { return addPairsLS(key, maxpairs, min0, max0, min1, max1, pvalue, bs_action, sigup, ptr, P1, S1, P2, S2); }
  
  QxPairsLS*        addPairsLS(const bhbkey_t& key, int minpairs, int maxpairs, int min0, int max0, int min1, int max1, QVector<QPair<int,int>> value, QVector<QPair<int,int>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* =NULL);
  QxPairsLS*        addPairsLS(const bhbkey_t& key, int minpairs, int maxpairs, int min0, int max0, float min1, float max1, QVector<QPair<int,float>> value, QVector<QPair<int,float>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* =NULL, int precision=1, int singlesteporder=1);
  QxPairsLS*        addPairsLS(const bhbkey_t& key, int minpairs, int maxpairs, float min0, float max0, int min1, int max1, QVector<QPair<float,int>> value, QVector<QPair<float,int>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* =NULL, int precision=1, int singlesteporder=1);
  QxPairsLS*        addPairsLS(const bhbkey_t& key, int minpairs, int maxpairs, float min0, float max0, float min1, float max1, QVector<QPair<float, float>> value, QVector<QPair<float, float>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* =NULL, int precision1=1, int singlesteporder1=1, int precision2=1, int singlesteporder2=1);
  template <int P, int S=0>
  QxPairsLS*        addPairsLSP(const bhbkey_t& key, int minpairs, int maxpairs, int min0, int max0, float min1, float max1, QVector<QPair<int,float>> value, QVector<QPair<int,float>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* ptr=NULL)
  { return addPairsLS(key, minpairs, maxpairs, min0, max0, min1, max1, value, pvalue, bs_action, sigup, ptr, P, S); }
  template <int P, int S=0>
  QxPairsLS*        addPairsLSP(const bhbkey_t& key, int minpairs, int maxpairs, float min0, float max0, int min1, int max1, QVector<QPair<float,int>> value, QVector<QPair<float,int>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* ptr=NULL)
  { return addPairsLS(key, minpairs, maxpairs, min0, max0, min1, max1, value, pvalue, bs_action, sigup, ptr, P, S); }
  template <int P1, int S1, int P2, int S2>
  QxPairsLS*        addPairsLSP(const bhbkey_t& key, int minpairs, int maxpairs, float min0, float max0, float min1, float max1, QVector<QPair<float,float>> value, QVector<QPair<float,float>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* ptr=NULL)
  { return addPairsLS(key, minpairs, maxpairs, min0, max0, min1, max1, value, pvalue, bs_action, sigup, ptr, P1, S1, P2, S2); }
public:
  bool              watchBool(const bhbkey_t& key, bool value);
  int               watchInt(const bhbkey_t& key, int value);
  int               watchHex(const bhbkey_t& key, int value);
  unsigned int      watchUInt(const bhbkey_t& key, unsigned int value);
  float             watchFloat(const bhbkey_t& key, float value);
  float             watchUFloat(const bhbkey_t& key, float value);
  double            watchDouble(const bhbkey_t& key, double value);
  QString           watchText(const bhbkey_t& key, const QString& value);
  QStringList       watchStrings(const bhbkey_t& key, const QStringList& value);
  QByteArray        watchBytes(const bhbkey_t& key, const QByteArray& value);
  
  QRect             watchRect(const bhbkey_t& key, QRect value);
  QPoint            watchPoint(const bhbkey_t& key, QPoint value);
  QSize             watchSize(const bhbkey_t& key, QSize value);
public:
  bool                      manualUpdate(const bhbkey_t& key, const QVariant& value, bool wdgSet=true); /// write&storeptr&remit; only write in sets if not
  bool                      manualUpdateIfContains(const bhbkey_t& key, const QVariant& value, bool wdgSet=true); /// write&storeptr&remit if contains key; only write in sets if not
  
  BSBuilderManualUpdater*   createManualUpdater(const bhbkey_t& key, QObject* parent=NULL); /// not safe!!
  BSBuilderManualUpdater*   createManualUpdaterBool(const bhbkey_t& key, bool value, bool* pvalue, bool ptrlocal=true, QObject* parent=NULL);
  BSBuilderManualUpdater*   createManualUpdaterInt(const bhbkey_t& key, int value, int* pvalue, bool ptrlocal=true, QObject* parent=NULL);
  BSBuilderManualUpdater*   createManualUpdaterHex(const bhbkey_t& key, int value, int* pvalue, bool ptrlocal=true, QObject* parent=NULL);
  BSBuilderManualUpdater*   createManualUpdaterUInt(const bhbkey_t& key, unsigned int value, unsigned int* pvalue, bool ptrlocal=true, QObject* parent=NULL);
  BSBuilderManualUpdater*   createManualUpdaterShort(const bhbkey_t& key, short value, short* pvalue, bool ptrlocal=true, QObject* parent=NULL);
  BSBuilderManualUpdater*   createManualUpdaterUShort(const bhbkey_t& key, unsigned short value, unsigned short* pvalue, bool ptrlocal=true, QObject* parent=NULL);
  BSBuilderManualUpdater*   createManualUpdaterFloat(const bhbkey_t& key, float value, float* pvalue, bool ptrlocal=true, QObject* parent=NULL);
  BSBuilderManualUpdater*   createManualUpdaterUFloat(const bhbkey_t& key, float value, float* pvalue, bool ptrlocal=true, QObject* parent=NULL);
  BSBuilderManualUpdater*   createManualUpdaterDouble(const bhbkey_t& key, double value, double* pvalue, bool ptrlocal=true, QObject* parent=NULL);
  BSBuilderManualUpdater*   createManualUpdaterText(const bhbkey_t& key, const QString& value, QString* pvalue, bool ptrlocal=true, QObject* parent=NULL);
  BSBuilderManualUpdater*   createManualUpdaterStrings(const bhbkey_t& key, const QStringList& value, QStringList* pvalue, bool ptrlocal=true, QObject* parent=NULL);
  BSBuilderManualUpdater*   createManualUpdaterBytes(const bhbkey_t& key, const QByteArray& value, QByteArray* pvalue, bool ptrlocal=true, QObject* parent=NULL);
  
  BSBuilderManualUpdater*   createManualUpdaterRect(const bhbkey_t& key, QRect value, QRect* pvalue, bool ptrlocal=true, QObject* parent=NULL);
  BSBuilderManualUpdater*   createManualUpdaterPoint(const bhbkey_t& key, QPoint value, QPoint* pvalue, bool ptrlocal=true, QObject* parent=NULL);
  BSBuilderManualUpdater*   createManualUpdaterSize(const bhbkey_t& key, QSize value, QSize* pvalue, bool ptrlocal=true, QObject* parent=NULL);
signals:
  
  void  sectionLoaded(int);
public slots:
//  void  update_readonlies(); // equal sigidx == 0
//  void  update_readonlies(int sigidx);
  
  void  detachWidgets();
  void  detachNotifications();
  void  detachAll();
private slots:
  void  slt_changedtext(const QString&);
  void  slt_changededit();
  void  slt_changedbool(bool);
  void  slt_changedint(bool);
  void  slt_changedidx(int);
  void  slt_changedidxucx(int);
  void  slt_changedreslider(int);
  void  slt_changeddouble(double);
  void  slt_changedsplitter(int, int);
  
  void  slt_changedsingles_lv_local(int row);
  void  slt_changedsingles_lv_global();
  void  slt_changedsingles_ls_local(int row);
  void  slt_changedsingles_ls_global();
  
  void  slt_changedpairs_lv_local(int row);
  void  slt_changedpairs_lv_global();
  void  slt_changedpairs_ls_local(int row);
  void  slt_changedpairs_ls_global();
private:
  void  do_updateView(bhbelem_t *be);
  void  do_updatePointer(bhbelem_t *be);
  void  do_updateEmit(const bhbkey_t &key, bhbelem_t *be);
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
  void            update(const QVariant&);
  const QVariant& watch() const;
public slots:
  void            updateBool(bool value);
  void            updateInt(int value);
  void            updateUInt(unsigned int value);
  void            updateShort(short value);
  void            updateUShort(unsigned short value);
  void            updateFloat(float value);
  void            updateUFloat(float value);
  void            updateDouble(double value);
  void            updateText(const QString& value);
  void            updateStrings(const QStringList& value);
  void            updateBytes(const QByteArray& value);
  
  void            updateRect(const QRect& value);
  void            updatePoint(const QPoint& value);
  void            updateSize(const QSize& value);
public:
  bool            watchBool() const;
  int             watchInt() const;
  int             watchHex() const;
  unsigned int    watchUInt() const;
  short           watchShort() const;
  unsigned short  watchUShort() const;
  float           watchFloat() const;
  float           watchUFloat() const;
  double          watchDouble() const;
  QString         watchText() const;
  QStringList     watchStrings() const;
  QByteArray      watchBytes() const;
  
  QRect           watchRect() const;
  QPoint          watchPoint() const;
  QSize           watchSize() const;
};

#endif // BSHASHBUILDER_H
/*
#define _DEF_1F_PAIRS1(P)     QxPairsLS*        addPairsLS_P##P(const bhbkey_t& key, int maxpairs, int min0, int max0, float min1, float max1, QVector<QPair<int,float>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* ptr=NULL){ return addPairsLS(key, maxpairs, min0, max0, min1, max1, pvalue, bs_action, sigidx, ptr, P, 0); } \
                              QxPairsLS*        addPairsLS_P##P(const bhbkey_t& key, int maxpairs, float min0, float max0, int min1, int max1, QVector<QPair<float,int>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* ptr=NULL){ return addPairsLS(key, maxpairs, min0, max0, min1, max1, pvalue, bs_action, sigidx, ptr, P, 0); }
#define _DEF_1F_PAIRS2(P, S)  QxPairsLS*        addPairsLS_P##P##S(const bhbkey_t& key, int maxpairs, int min0, int max0, float min1, float max1, QVector<QPair<int,float>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* ptr=NULL){ return addPairsLS(key, maxpairs, min0, max0, min1, max1, pvalue, bs_action, sigidx, ptr, P, S); } \
                              QxPairsLS*        addPairsLS_P##P##S(const bhbkey_t& key, int maxpairs, float min0, float max0, int min1, int max1, QVector<QPair<float,int>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* ptr=NULL){ return addPairsLS(key, maxpairs, min0, max0, min1, max1, pvalue, bs_action, sigidx, ptr, P, S); }
#define _DEF_2F_PAIRS1(P1, P2)          QxPairsLS*        addPairsLS_P##P1##P##P2(const bhbkey_t& key, int maxpairs, float min0, float max0, float min1, float max1, QVector<QPair<float,float>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* ptr=NULL){ return addPairsLS(key, maxpairs, min0, max0, min1, max1, pvalue, bs_action, sigidx, ptr, P1, 0, P2, 0); }
#define _DEF_2F_PAIRS2(P1, S1, P2, S2)  QxPairsLS*        addPairsLS_P##P1##S1##P##P2##S2(const bhbkey_t& key, int maxpairs, float min0, float max0, float min1, float max1, QVector<QPair<float,float>>*  pvalue=NULL, int bs_action=BSB_NOFLAGS, IBSFeedback* sigup=nullptr, QxPairsLS* ptr=NULL){ return addPairsLS(key, maxpairs, min0, max0, min1, max1, pvalue, bs_action, sigidx, ptr, P1, S1, P2, S2); }
//  _DEF_1F_PAIRS1(1) _DEF_1F_PAIRS2(1, 1) _DEF_1F_PAIRS2(1, 2)       _DEF_2F_PAIRS1(1, 2)  _DEF_2F_PAIRS1(2, 1)  _DEF_2F_PAIRS1(1, 3)  _DEF_2F_PAIRS1(3, 1)  _DEF_2F_PAIRS1(2, 3)  _DEF_2F_PAIRS1(3, 2)
//  _DEF_1F_PAIRS1(2) _DEF_1F_PAIRS2(2, 1) _DEF_1F_PAIRS2(2, 2)       _DEF_2F_PAIRS2(1,1,2,1) _DEF_2F_PAIRS2(1,1,2,2) _DEF_2F_PAIRS2(2,1,1,1) _DEF_2F_PAIRS2(2,2,1,1) _DEF_2F_PAIRS2(2,1,2,1) _DEF_2F_PAIRS2(2,2,2,2)
//  _DEF_1F_PAIRS1(3) _DEF_1F_PAIRS2(3, 2) _DEF_1F_PAIRS2(3, 3)       _DEF_2F_PAIRS2(1,1,3,2) _DEF_2F_PAIRS2(1,1,3,3) _DEF_2F_PAIRS2(2,1,3,2) _DEF_2F_PAIRS2(2,2,3,3)
//  _DEF_1F_PAIRS1(4) _DEF_1F_PAIRS2(4, 2) _DEF_1F_PAIRS2(4, 3)       _DEF_2F_PAIRS2(3,2,1,1) _DEF_2F_PAIRS2(3,3,1,1) _DEF_2F_PAIRS2(3,2,2,1) _DEF_2F_PAIRS2(3,3,2,2)
//  _DEF_1F_PAIRS1(5) _DEF_1F_PAIRS2(5, 3) _DEF_1F_PAIRS2(5, 4)
*/
