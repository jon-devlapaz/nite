from pathlib import Path
import unreal as u
root=Path(u.Paths.convert_relative_path_to_full(u.Paths.project_dir()))
src=(root/'Tools/import.py').read_text()
exec(src[:src.index('batch([f')]);batch(list((root).glob('WildBird*.wav')))
for i in range(9):
 wave=load('WildBird'+str(i));wave.set_editor_property('looping',False);save(wave)
u.log('NITE_BIRDS_IMPORTED')
