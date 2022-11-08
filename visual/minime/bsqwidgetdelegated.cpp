#include "BSqWidgetDelegated.h"

#include "BSStandardMachines.h"
#include "xchg/BSMemory.h"

#include "kit_struct.h"
#include "kit_objexpand.h"
#include "objexpands/kit_objexpand_serialize.h"
#include "kit_memdelivery.h"
#include "kit_dbggenerator.h"

#include <QStack>
#include <QScrollArea>
#include <QGroupBox>
#include <QFormLayout>
#include <QLabel>
#include <QTextEdit>
#include <QLineEdit>
#include <QBoxLayout>
#include <QWidget>
#include <QTimer>
#include <QSignalMapper>


#include <QRect>
#include <QPalette>
#include <QPoint>


#define GENERATOR

BSWidgetDelegated::BSWidgetDelegated(BSMemory *memin, BSMemory *memout): m_widget(0), m_activeDelivery(0), m_pInputMem(memin), m_pOutputMem(memout)
{
  m_validTimer = new QTimer();
  m_validTimer->setSingleShot(true);
  connect(m_validTimer, SIGNAL(timeout()), this, SLOT(validAnalysisTimeout()));
  m_validState = 0;
  
}

void BSWidgetDelegated::setWidget(QWidget* q)
{
  m_widget = q;
}

void BSWidgetDelegated::validateCheck()
{
  emit delegmStateChanged(DM_VALIDATED); 
}

void BSWidgetDelegated::validateSendDelivery()
{
  if (m_activeDelivery)
  {
    bool    lvalid = m_validState == 0;
#ifdef GENERATOR
    OEX_DCL_PrinterMDD(m_activeDelivery, lvalid? "DATA_VALID!" : "INVALIDDATA!!!!!")();
#endif
    emit delegmStateChanged(DM_TRANSFERRED);
  }
}

class   MyValidator
{
public:
  virtual     bool    validate(const QString& text, void* dataptr)=0;
  virtual     ~MyValidator(){}
};

struct HookLink
{
  void*           root;
  KIT_Object*     dstack[32];
  size_t          dscount;
};

struct  VCTT: public QObjectUserData
{
  MyValidator*    pValidator;
  HookLink*       pLink;
  bool            wasValid;
};

class   MyValidatorTrue: public MyValidator
{
public:
  virtual     bool    validate(const QString& text){ return true; }
};
class   MyValidator_string: public MyValidator
{
  unsigned int m_maxlen;
public:
  MyValidator_string(unsigned int maxlen): m_maxlen(maxlen){}
  virtual bool validate(const QString& text, void* dataptr)
  {
    bool valid = text.length() < m_maxlen;
    if (valid && dataptr){ memcpy(dataptr, text.toStdString().c_str(), text.length()); } 
    return valid;
  }
};

#define MYVALIDATOR(type, textfunc) class   MyValidator_##type: public MyValidator { \
  virtual bool validate(const QString& text, void* dataptr){ \
    bool valid = false; type value = text.textfunc(&valid); if (valid && dataptr)    *(type*)dataptr = value;    return valid; } \
  };

MYVALIDATOR(float, toFloat)
MYVALIDATOR(int, toInt)
MYVALIDATOR(double, toDouble)
MYVALIDATOR(uint, toUInt)
MYVALIDATOR(short, toShort)
MYVALIDATOR(ushort, toUShort)

class   MyValidator_unknown: public MyValidator
{
  protected:
  virtual bool validate(const QString& text, void* dataptr){   return false; }
};

class   MyValidator_blocktrue: public MyValidator
{
protected:
  virtual bool validate(const QString&, void*){   return true; }
};

struct  stackdata
{
  QWidget*        widget;
  QBoxLayout*     layout;
};

static ptrdiff_t	getOffset(const KIT_Object* dstack[], unsigned int dscount)
{
  ptrdiff_t	result = 0;
  for (unsigned int i = 0; i < dscount; ++i)
  {
    result += KIT_Delivery::getOffset(dstack[i]);
    if (dstack[i]->getType() == KTYPE_array)
    {
      dimminfo_t  di = ((KIT_ObjectArray*)dstack[i])->getDimmInfo();
      unsigned int offset = 0;
      for (unsigned int i=0; i<di.count; i++)
      {
        unsigned int localoffset = 1;
        for (unsigned int j=i+1; j<di.count; j++)
          localoffset *= di.dimms[j].size;
        offset += di.dimms[i].xmp_offset*localoffset;
      }
      result += offset;
    }
  }
  return result;
}

void BSWidgetDelegated::outputTextChanged(const QString &text)
{
  QLineEdit*  ple = (QLineEdit*)sender();
  VCTT*       pVctt = (VCTT*)ple->userData(0);
  void* data = (char*)pVctt->pLink->root + ::getOffset((const KIT_Object**)pVctt->pLink->dstack, pVctt->pLink->dscount);
  bool    isvalid = pVctt->pValidator->validate(text, data);
  if (!isvalid)
  {
    ple->setStyleSheet("QLineEdit { background: #FFC0C0 }");
    if (pVctt->wasValid == true)  m_validState--;
  }
  else
  {
    ple->setStyleSheet("QLineEdit { background: white }");
    if (pVctt->wasValid == false) m_validState++;
  }
  pVctt->wasValid = isvalid;
  emit delegmStateChanged(DM_ONVALIDATION);
  m_validTimer->start(500);
}

void  BSWidgetDelegated::validAnalysisTimeout()
{
  if (m_validState == 0)
    emit delegmStateChanged(DM_VALIDATED);
  else if (m_validState < 0)
    emit delegmStateChanged(DM_NOTVALID);
}

OEX_BEGIN_2(OEX_DCL_Constructor, QWidget*, m_widget, BSWidgetDelegated*, model)
  QStack<stackdata>        m_stack;
  stackdata                m_active;
OEX_INIT
  m_active.widget = new QWidget;
OEX_OBJECT(obj)
OEX_HOLDER_IN(oh)
    m_active.layout = new QVBoxLayout();
    m_active.layout->addStretch(1);
OEX_HOLDER_OUT(oh)
    m_active.layout->addStretch(1);
    m_active.widget->setLayout(m_active.layout);

    QScrollArea*    scrollArea = new QScrollArea;
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setWidgetResizable(true);
    scrollArea->setWidget(m_active.widget);
    
    QBoxLayout*    layout = new QVBoxLayout();
    layout->addWidget(scrollArea);
    QLayout* pPrevious = m_widget->layout();
    if (pPrevious)  delete pPrevious;
    m_widget->setLayout(layout);
OEX_COMPOSITE_IN(ocl)
    m_stack.push(m_active);
    m_active.widget = new QGroupBox(QString::fromUtf8("Структура:    ")+QString::fromUtf8(tagnameru(ocl->getTag())));
    m_active.layout = new QVBoxLayout();
    m_active.layout->addStretch(1);
OEX_COMPOSITE_OUT(ocl)
    m_active.layout->addStretch(1);
    m_active.widget->setLayout(m_active.layout);
    QWidget*    tmp = m_active.widget;
    m_active = m_stack.pop();
    m_active.layout->addWidget(tmp);
OEX_ARRAY_IN(oarr, di)
    m_stack.push(m_active);
    m_active.widget = new QGroupBox(QString::fromUtf8("Массив:       ")+QString::fromUtf8(tagnameru(oarr->getTag())));
    m_active.layout = new QVBoxLayout();
    m_active.layout->addStretch(1);
    
    QFormLayout *dimmlayout = new QFormLayout;
    dimmlayout->setRowWrapPolicy(QFormLayout::DontWrapRows);
    dimmlayout->setFieldGrowthPolicy(QFormLayout::FieldsStayAtSizeHint);
    dimmlayout->setFormAlignment(Qt::AlignHCenter | Qt::AlignTop);
    dimmlayout->setLabelAlignment(Qt::AlignLeft);
    for (unsigned int i=0; i<di.count; i++)
    {
        QLabel  *tmpEdit = new QLabel(QString::number(di.dimms[i].size));
        tmpEdit->setMaximumWidth(40);
        tmpEdit->setFrameStyle(QFrame::Panel | QFrame::Raised);
        dimmlayout->addRow(QString::fromUtf8(tagnameru(di.dimms[i].tag)), tmpEdit);        
    }
    m_active.layout->addLayout(dimmlayout);
    OEX_NODEEP
OEX_ARRAY_OUT(oarr)
    m_active.layout->addStretch(1);
    m_active.widget->setLayout(m_active.layout);
    QWidget*    tmp = m_active.widget;
    m_active = m_stack.pop();
    m_active.layout->addWidget(tmp);
OEX_FIELD(obj)
  QFrame  *frame = new QFrame();
  frame->setFrameStyle(QFrame::Box | QFrame::Plain);
  frame->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Maximum);
  QHBoxLayout* local = new QHBoxLayout();
//    local->addStretch(1);
  
  QLabel*     pLabel = new QLabel(QString::fromUtf8(tagnameru(obj->getTag())));
  pLabel->setMinimumWidth(200);
  local->addWidget(pLabel, 0, Qt::AlignHCenter);
  
  HookLink* pHook = (HookLink*)((CTT_MEMStruct*)obj->getContent())->hook;
  QLineEdit*  pField = new QLineEdit;
  {
    if (pHook)
    {
      void* data = (char*)pHook->root + ::getOffset((const KIT_Object**)pHook->dstack, pHook->dscount);
      if (KTYPE_ISNUMERIC(obj->getType()))
      {
        kitprint   numstr;
        KTYPE_CONVERT(KTYPE_kitprint, numstr, obj->getType(), data);
        pField->setText((const char*)numstr);
      }
      else if (KTYPE_ISSTRING(obj->getType()))
      {
        pField->setText((const char*)data);
      }
      else
        pField->setText("?");
    }
  }
  pField->setAlignment(Qt::AlignRight);
  local->addWidget(pField, 0, Qt::AlignHCenter);
  QLabel*     pLabelType = new QLabel(KTYPE_NAME(obj->getType()));
  pLabelType->setMinimumWidth(60);
  local->addWidget(pLabelType, 0, Qt::AlignHCenter);
  frame->setLayout(local);
  m_active.layout->addWidget(frame, 0, Qt::AlignHCenter);

  MyValidator*  pValidator = NULL;
  if (KTYPE_ISSTRING(obj->getType()))
    pValidator = new MyValidator_string(256);
  else if (KTYPE_ISNUMERIC(obj->getType()))
  {
    if (obj->getType() == KTYPE_float)  pValidator = new MyValidator_float;
    else if (obj->getType() == KTYPE_double)  pValidator = new MyValidator_double;
    else if (obj->getType() == KTYPE_float)  pValidator = new MyValidator_float;
    else if (obj->getType() == KTYPE_uint)  pValidator = new MyValidator_uint;
    else if (obj->getType() == KTYPE_int)  pValidator = new MyValidator_int;
    else
      pValidator = new MyValidator_unknown;
  }
  else
  {
    pValidator = new MyValidator_blocktrue;
    pField->setText(QString::fromUtf8("недоступно"));
    pField->setAlignment(Qt::AlignHCenter);
    pField->setEnabled(false);
  }
  
  VCTT*   pvctt = new VCTT;
  pvctt->pLink = pHook;
  pvctt->pValidator = pValidator;
  pvctt->wasValid = true;
  pField->setUserData(0, (QObjectUserData*)pvctt);
  QObject::connect(pField, SIGNAL(textChanged(QString)), model, SLOT(outputTextChanged(QString)));
OEX_FINISH
OEX_END

int oex_processor_sdef_vcttize(KIT_Object*	objs[], size_t count, void* extent)
{
  if (objs[count-1]->getContentView() != CV_MEMLINK)
    return 1;
  CTT_MEMStruct*  kms = (CTT_MEMStruct*)objs[count-1]->getContent();
  HookLink*   pVctt = (HookLink*)kms->hook;
  if (pVctt == NULL)
  {
    pVctt = new HookLink;
    kms->hook = pVctt;
  }
  pVctt->root = extent;//(void*)((char*)extent + KIT_Delivery::getOffset(objs[0]));
  for (unsigned int i=0; i<count; i++)
    pVctt->dstack[i] = objs[i];
  pVctt->dscount = count;
  return 0;
}

void BSWidgetDelegated::constructDelivery()
{
  if (m_activeDelivery)    mdalloc::destroy(m_activeDelivery);
  KIT_ObjectHolding oh;
  char* buffer;
  m_pInputMem->outerGetMemory(buffer);
  deserialize(buffer, &oh, NULL);
  m_pInputMem->outerReleaseMemory();
  deployDelivery(oh, false);
}

#include "impose/kit_impose.h"
void BSWidgetDelegated::debugGenerateDelivery()
{
  KIT_ObjectHolding oj;
  _KIT_Generator    kgen(&oj);
  kgen << KTYPE_uint << KTYPE_int;
  kgen << KTYPE_double;
  kgen++;
  //    kgen->setFlag(KOF_ZERO);
  //    kgen.d1Int(5);
  kgen.d1Float(5);
  kgen << KTYPE_uint << KTYPE_int << KTYPE_float;
  kgen--;
  //    kgen.d1Int(5);
  kgen << KTYPE_uint;
  _KIT_GenPolitics_TagsEmpty  gpte;
  _KIT_GenPolitics_Tags* old = kgen.setGPTags(&gpte);
  kgen << KTYPE_int;
  old->getNextTag();
  kgen.setGPTags(old);
  kgen << KTYPE_float;
  kgen << KTYPE_short;
  imposeRaw((KIT_IPrimeDef*)&oj, "5;2;1.1;([8];3...);9;8;7;6;5...");

  deployDelivery(oj, true);
}

void BSWidgetDelegated::deployDelivery(KIT_ObjectHolding &oh, bool raw)
{
  destructDelivery();
//  if (m_activeDelivery) mdalloc::destroy(m_activeDelivery);
  if (raw)
    mdalloc::MDFabricWRaw((const KIT_ObjectHolding&)oh)(&m_activeDelivery);
  else
    mdalloc::MDFabric(oh, true)(&m_activeDelivery);
  
  OEX_DCL_Printer(m_activeDelivery, "KTC: deserialized")();
  m_activeDelivery->processContentDef32(PCO_SUM_ALL, oex_processor_sdef_vcttize, (void*)m_activeDelivery->membuffer());
  OEX_DCL_Constructor(m_activeDelivery, m_widget, this)();
  emit delegmStateChanged(DM_CONSTRUCTED);
}

void BSWidgetDelegated::destructDelivery()
{
  QLayout*    pLayout = m_widget->layout();
  if (pLayout)
  {
    QLayoutItem*    child;
    while ((child = pLayout->takeAt(0)) != 0)
    {
      child->widget()->deleteLater();
      delete child;
    }
    delete pLayout;
  }
  if (m_activeDelivery)
  {
    mdalloc::destroy(m_activeDelivery);
    m_activeDelivery = NULL;
    emit delegmStateChanged(DM_DESTROYED);
  }  
}
