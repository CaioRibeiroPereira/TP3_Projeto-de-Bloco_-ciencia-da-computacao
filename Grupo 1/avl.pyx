cdef class Node:
    cdef public object key
    cdef public object value
    cdef Node left
    cdef Node right
    cdef int height

    def __init__(self, key, value):
        self.key = key.lower()
        self.value = value
        self.left = None
        self.right = None
        self.height = 1


cdef class AVLTree:
    cdef Node root
    cdef int size

    def __init__(self):
        self.root = None
        self.size = 0

    #  AUX 
    cdef int get_height(self, Node n):
        if n is None:
            return 0
        return n.height

    cdef int get_balance(self, Node n):
        if n is None:
            return 0
        return self.get_height(n.left) - self.get_height(n.right)

    #  ROTAÇÕES 
    cdef Node rotate_right(self, Node y):
        cdef Node x = y.left
        cdef Node T2 = x.right

        x.right = y
        y.left = T2

        y.height = 1 + max(self.get_height(y.left), self.get_height(y.right))
        x.height = 1 + max(self.get_height(x.left), self.get_height(x.right))

        return x

    cdef Node rotate_left(self, Node x):
        cdef Node y = x.right
        cdef Node T2 = y.left

        y.left = x
        x.right = T2

        x.height = 1 + max(self.get_height(x.left), self.get_height(x.right))
        y.height = 1 + max(self.get_height(y.left), self.get_height(y.right))

        return y

    #  INSERÇÃO 
    cdef Node _insert(self, Node node, object key, object value):
        cdef int balance

        if node is None:
            self.size += 1
            return Node(key, value)

        if key < node.key:
            node.left = self._insert(node.left, key, value)
        elif key > node.key:
            node.right = self._insert(node.right, key, value)
        else:
            node.value = value
            return node

        node.height = 1 + max(self.get_height(node.left), self.get_height(node.right))
        balance = self.get_balance(node)

        if balance > 1 and key < node.left.key:
            return self.rotate_right(node)

        if balance < -1 and key > node.right.key:
            return self.rotate_left(node)

        if balance > 1 and key > node.left.key:
            node.left = self.rotate_left(node.left)
            return self.rotate_right(node)

        if balance < -1 and key < node.right.key:
            node.right = self.rotate_right(node.right)
            return self.rotate_left(node)

        return node

    def insert(self, key, value):
        self.root = self._insert(self.root, key.lower(), value)

    #  BUSCA 
    def search(self, key):
        cdef Node node = self.root
        key = key.lower()

        while node is not None:
            if key == node.key:
                return node.value
            elif key < node.key:
                node = node.left
            else:
                node = node.right

        return None

    # INORDER 
    cdef void _inorder(self, Node node, list result):
        if node is not None:
            self._inorder(node.left, result)
            result.append((node.key, node.value))
            self._inorder(node.right, result)

    def inorder(self):
        result = []
        self._inorder(self.root, result)
        return result

    # REMOÇÃO 
    cdef Node get_min(self, Node node):
        while node.left is not None:
            node = node.left
        return node

    cdef Node _delete(self, Node root, object key):
        cdef Node temp
        cdef int balance

        if root is None:
            return root

        if key < root.key:
            root.left = self._delete(root.left, key)

        elif key > root.key:
            root.right = self._delete(root.right, key)

        else:
            self.size -= 1

            if root.left is None:
                return root.right
            elif root.right is None:
                return root.left

            temp = self.get_min(root.right)

            root.key = temp.key
            root.value = temp.value

            root.right = self._delete(root.right, temp.key)

        root.height = 1 + max(self.get_height(root.left), self.get_height(root.right))
        balance = self.get_balance(root)

        if balance > 1:
            if self.get_balance(root.left) >= 0:
                return self.rotate_right(root)
            else:
                root.left = self.rotate_left(root.left)
                return self.rotate_right(root)

        if balance < -1:
            if self.get_balance(root.right) <= 0:
                return self.rotate_left(root)
            else:
                root.right = self.rotate_right(root.right)
                return self.rotate_left(root)

        return root

    def delete(self, key):
        self.root = self._delete(self.root, key.lower())

    #  INFO
    def get_height_tree(self):
        return self.get_height(self.root)

    def get_size(self):
        return self.size