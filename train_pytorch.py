# import os, json, time
# from pathlib import Path
# import torch
# import torch.nn as nn
# from torch.utils.data import DataLoader
# from torchvision import datasets, transforms, models

# DATA_DIR = "dataset"
# IMG_SIZE = 224
# BATCH = 32
# EPOCHS = 10
# LR = 1e-3
# DEVICE = "cuda" if torch.cuda.is_available() else "cpu"
# OUT_DIR = "artifacts_pytorch"
# Path(OUT_DIR).mkdir(parents=True, exist_ok=True)

# # 1) Transforms
# train_tfm = transforms.Compose([
#     transforms.Resize((IMG_SIZE, IMG_SIZE)),
#     transforms.RandomHorizontalFlip(),
#     transforms.RandomRotation(10),
#     transforms.ToTensor(),
#     transforms.Normalize(mean=[0.485,0.456,0.406], std=[0.229,0.224,0.225]),
# ])
# val_tfm = transforms.Compose([
#     transforms.Resize((IMG_SIZE, IMG_SIZE)),
#     transforms.ToTensor(),
#     transforms.Normalize(mean=[0.485,0.456,0.406], std=[0.229,0.224,0.225]),
# ])

# # 2) Datasets & Loaders
# train_ds = datasets.ImageFolder(os.path.join(DATA_DIR, "train"), transform=train_tfm)
# val_ds   = datasets.ImageFolder(os.path.join(DATA_DIR, "val"),   transform=val_tfm)
# train_dl = DataLoader(train_ds, batch_size=BATCH, shuffle=True, num_workers=2)
# val_dl   = DataLoader(val_ds,   batch_size=BATCH, shuffle=False, num_workers=2)

# class_names = train_ds.classes
# num_classes = len(class_names)
# with open(os.path.join(OUT_DIR, "labels.txt"), "w") as f:
#     for i, c in enumerate(class_names):
#         f.write(f"{i} {c}\n")

# # 3) Model (Transfer Learning: ResNet18)
# model = models.resnet18(weights=models.ResNet18_Weights.IMAGENET1K_V1)
# model.fc = nn.Linear(model.fc.in_features, num_classes)
# model = model.to(DEVICE)

# criterion = nn.CrossEntropyLoss()
# optimizer = torch.optim.Adam(model.parameters(), lr=LR)

# best_acc = 0.0
# for epoch in range(EPOCHS):
#     model.train()
#     tr_loss, tr_correct, tr_total = 0.0, 0, 0
#     for x, y in train_dl:
#         x, y = x.to(DEVICE), y.to(DEVICE)
#         optimizer.zero_grad()
#         out = model(x)
#         loss = criterion(out, y)
#         loss.backward()
#         optimizer.step()
#         tr_loss += loss.item() * x.size(0)
#         tr_correct += (out.argmax(1) == y).sum().item()
#         tr_total += x.size(0)

#     model.eval()
#     val_correct, val_total = 0, 0
#     with torch.no_grad():
#         for x, y in val_dl:
#             x, y = x.to(DEVICE), y.to(DEVICE)
#             out = model(x)
#             val_correct += (out.argmax(1) == y).sum().item()
#             val_total += x.size(0)

#     tr_loss /= tr_total
#     tr_acc = tr_correct / tr_total
#     val_acc = val_correct / val_total
#     print(f"Epoch {epoch+1}/{EPOCHS} | loss {tr_loss:.4f} | train_acc {tr_acc:.4f} | val_acc {val_acc:.4f}")

#     # save best
#     if val_acc > best_acc:
#         best_acc = val_acc
#         torch.save(model.state_dict(), os.path.join(OUT_DIR, "best_resnet18.pth"))

# # 4) Export to ONNX
# dummy = torch.randn(1,3,IMG_SIZE,IMG_SIZE).to(DEVICE)
# model.eval()
# torch.onnx.export(
#     model, dummy, os.path.join(OUT_DIR, "model.onnx"),
#     input_names=["input"], output_names=["logits"],
#     dynamic_axes={"input": {0: "batch"}, "logits": {0: "batch"}},
#     opset_version=13
# )
# print("Saved:", os.path.join(OUT_DIR, "model.onnx"))
