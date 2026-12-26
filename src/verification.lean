
-- Identity morphisms
def ident {A : Type} : A → A :=
  fun x => x

-- Function composition
def compose {A B C : Type}
    (g : B → C) (f : A → B) : A → C :=
  fun x => g (f x)

-- Functor<std::vector> fmap operation
def fmap {A B : Type}
    (f : A → B) (xs : Array A) : Array B :=
  xs.map f

-- Proves identity morphism preservation law for fmap
theorem fmap_identity {A : Type} (xs : Array A) :
    fmap ident xs = xs := by
  unfold fmap ident
  exact Array.map_id xs

-- Proves composition preservation law for fmap
theorem fmap_composition
    {A B C : Type}
    (g : B → C)
    (f : A → B)
    (xs : Array A) :
    fmap (compose g f) xs =
      fmap g (fmap f xs) := by
  simp [fmap, compose]
