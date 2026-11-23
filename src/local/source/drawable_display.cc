#include <drawable_display.hh>


nmd::DrawableDisplay::DrawableDisplay   (wxWindow* parent,
                                         nmd::RGB_Pallet* r,
                                         nmd::Scaler* s) :
    DisplayPanel(parent),
    pallet{r},
    scaler{s}
{
}


void nmd::DrawableDisplay::updateDisplay() {
  wxSize currentSize = this->GetClientSize();
  const int width  = currentSize.GetWidth();
  const int height = currentSize.GetHeight();
  scaler->setDevice(height, width);

  Refresh(false);
}


void nmd::DrawableDisplay::OnPaint(wxPaintEvent& event) {
  wxAutoBufferedPaintDC dc(this);
  dc.Clear();
  for (Drawable* obj : objects) {
    obj->paint(dc, pallet, scaler);
  }
}



void nmd::DrawableDisplay::add(Drawable* obj) {
  objects.push_back(obj);
}

