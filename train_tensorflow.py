# import os
# import tensorflow as tf

# DATA_DIR = "dataset"
# IMG_SIZE = (224, 224)
# BATCH = 32
# EPOCHS = 10
# OUT_DIR = "artifacts_tf"
# os.makedirs(OUT_DIR, exist_ok=True)

# train_ds = tf.keras.preprocessing.image_dataset_from_directory(
#     os.path.join(DATA_DIR, "train"), image_size=IMG_SIZE, batch_size=BATCH)
# val_ds = tf.keras.preprocessing.image_dataset_from_directory(
#     os.path.join(DATA_DIR, "val"), image_size=IMG_SIZE, batch_size=BATCH)

# class_names = train_ds.class_names
# with open(os.path.join(OUT_DIR, "labels.txt"), "w") as f:
#     for i, c in enumerate(class_names):
#         f.write(f"{i} {c}\n")

# AUTOTUNE = tf.data.AUTOTUNE
# train_ds = train_ds.prefetch(AUTOTUNE)
# val_ds = val_ds.prefetch(AUTOTUNE)

# base = tf.keras.applications.EfficientNetB0(include_top=False, input_shape=(224,224,3), weights="imagenet")
# base.trainable = False

# inp = tf.keras.Input(shape=(224,224,3))
# x = tf.keras.applications.efficientnet.preprocess_input(inp)
# x = base(x, training=False)
# x = tf.keras.layers.GlobalAveragePooling2D()(x)
# out = tf.keras.layers.Dense(len(class_names), activation="softmax")(x)
# model = tf.keras.Model(inp, out)

# model.compile(optimizer="adam", loss="sparse_categorical_crossentropy", metrics=["accuracy"])
# model.fit(train_ds, validation_data=val_ds, epochs=EPOCHS)

# # Save Keras model
# model.save(os.path.join(OUT_DIR, "model_keras"))

# # Export TFLite
# converter = tf.lite.TFLiteConverter.from_saved_model(os.path.join(OUT_DIR, "model_keras"))
# tflite_model = converter.convert()
# open(os.path.join(OUT_DIR, "model.tflite"), "wb").write(tflite_model)
# print("Saved:", os.path.join(OUT_DIR, "model.tflite"))
