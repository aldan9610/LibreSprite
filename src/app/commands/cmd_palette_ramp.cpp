// LibreSprite
// Copyright (C) 2026 LibreSprite contributors
//
// This program is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License version 2 as
// published by the Free Software Foundation.
//
// Palette Ramp command: fills the selected palette range with a linear
// interpolation between the first and the last selected palette entries.
// Implemented from scratch for LibreSprite based on the observable
// behavior of classic pixel-art editors (clean-room implementation).

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "app/commands/cmd_set_palette.h"
#include "app/commands/command.h"
#include "app/commands/commands.h"
#include "app/context.h"
#include "app/context_access.h"
#include "app/modules/palettes.h"
#include "app/ui/color_bar.h"
#include "app/ui/palette_view.h"
#include "doc/color.h"
#include "doc/palette.h"
#include "doc/sprite.h"
#include "ui/manager.h"

#include <memory>

namespace app {

class PaletteRampCommand : public Command {
public:
  PaletteRampCommand();
  Command* clone() const override { return new PaletteRampCommand(*this); }

protected:
  bool onEnabled(Context* context) override;
  void onExecute(Context* context) override;

private:
  // Returns the selected contiguous range [index1, index2] (index2 > index1),
  // or false when fewer than two entries are selected / selection is not
  // contiguous.
  bool getRange(int& index1, int& index2) const;
};

PaletteRampCommand::PaletteRampCommand()
  : Command("PaletteRamp",
            "Create Ramp",
            CmdRecordableFlag)
{
}

bool PaletteRampCommand::getRange(int& index1, int& index2) const
{
  PaletteView* view = ColorBar::instance()->getPaletteView();
  if (!view)
    return false;
  if (!view->getSelectedRange(index1, index2))
    return false;
  return (index2 > index1);
}

bool PaletteRampCommand::onEnabled(Context* context)
{
  int i1, i2;
  if (!(context->checkFlags(ContextFlags::ActiveDocumentIsWritable |
                            ContextFlags::HasActiveSprite)))
    return false;
  return getRange(i1, i2);
}

void PaletteRampCommand::onExecute(Context* context)
{
  int index1, index2;
  if (!getRange(index1, index2))
    return;

  ContextWriter writer(context);
  Sprite* sprite = writer.sprite();
  if (!sprite)
    return;

  const doc::Palette* pal = sprite->palette(writer.frame());
  if (!pal || pal->size() == 0 || index2 >= pal->size())
    return;

  auto newPalette = pal->clone();

  const doc::color_t first = pal->getEntry(index1);
  const doc::color_t last = pal->getEntry(index2);
  const int steps = index2 - index1;

  for (int i = index1; i <= index2; ++i) {
    double t = double(i - index1) / double(steps);
    const int r = int(doc::rgba_getr(first) + t * (double(doc::rgba_getr(last)) - double(doc::rgba_getr(first))));
    const int g = int(doc::rgba_getg(first) + t * (double(doc::rgba_getg(last)) - double(doc::rgba_getg(first))));
    const int b = int(doc::rgba_getb(first) + t * (double(doc::rgba_getb(last)) - double(doc::rgba_getb(first))));
    const int a = int(doc::rgba_geta(first) + t * (double(doc::rgba_geta(last)) - double(doc::rgba_geta(first))));
    newPalette->setEntry(i,
      doc::rgba((uint8_t)r, (uint8_t)g, (uint8_t)b, (uint8_t)a));
  }

  auto cmd = static_cast<SetPaletteCommand*>(
    CommandsModule::instance()->getCommandByName(CommandId::SetPalette));
  cmd->setPalette(newPalette.get());
  context->executeCommand(cmd);
}

Command* CommandFactory::createPaletteRampCommand()
{
  return new PaletteRampCommand;
}

} // namespace app
