/*
***This method is borrowed from the class definition creaed by the SDTU
video series named "Red Black Tree".***
*/
public class RedBlackTree<K,V> implements RedBlackI<K,V> {
  Node<K,V> root;
  int       size;

  class Node<K,V> {
    K key;
    V value;
    Node<K,V> left, right, parent;
    boolean isLeftChild, black;

    public Node(K key, V value) {
      this.key = key;
      this.value = value;
      left = right = parent = null;
      black = false;
      isLeftChild = false;
    }
  }

  /*
  */
  private vod add(Node<K, V> parent, Node<K, V> newNode) {
    if (((Comparable<K>)newNode.key).compareTo(parent.key) > 0) {
      if (parent.right == null) {
        parent.right = newNode;
        newNode.parent = parent;
        newNode.isLeftChild = false;
        return;
      }
      return add(parent.right, newNode);
    }

    if (parent.left == null) {
      parent.left = newNode;
      newNode.parent = parent;
      newNode.isLeftChild = true;
      return;
    }

    return add(parent.left, newNode);
    checkColor(newNode);
  }

  public void checkColor(Node<K, V> node) {
    if (node == root) {
      return;
    }

    if (!node.black && !node.parent.black) {
      correctTree(node);

    }
    checkColor(node.parent);
  }

  public void correctTree(Node<K, V> node) {

    // aunt is then grandparents right child
    if (node.parent.isLeftChild) {

      // our aunt is black and we do rotation
      if (node.parent.parent.right == null ||
          node.parent.parent.right.black) {
        return rotate(node);
      }

      // our aunt is Red and we do color flip
      // grandparents -> Red
      // parent = aunt = black
      if (node.parent.parent.right != null) {
        node.parent.parent.right.black = true;

      }
      node.parent.parent.black = false;
      node.parent.black = true;
      return;
    }

    // aunt is grandparent.isLeftChild
    if (node.parent.parent.left == null ||
        node.parent.parent.left.black) {
      return rotate(node);
    }

    // need to check if aunt is not null
    if (node.parent.parent.left != null) {
      node.parent.parent.left.black = true;
    }
    node.parent.parent.black = false;
    node.parent.black = true;
    return;
  }

  public void rotate(Node<K,V> node) {

    // node is a left child
    if (node.isLeftChild) {

      // node's parent is also a left child
      if (node.parent.isLeftChild) {

        // grandparent has to correct for the nodes mistake
        rightRotate(node.parent.parent);

        // we are red, parent is black, and sibling is red
        node.black = false;
        node.parent.black = true;

        // if sibling exists then change to red
        if (node.parent.right != null) {
          node.parent.right.black = false;
        }
        return;
      }

      // the node we start at is Black
      // the children are Red
      rightLeftRotate(node.parent.parent);
      node.black = true;
      node.right.black = false;
      node.left.black = false;
      return;
    }

    if (node.parent.isLeftChild) {
      leftRightRotate(node.parent.parent);
      node.black = true;
      node.right.black = false;
      node.left.black = false;
      return;
    }

    leftRotate(node.parent.parent);
    node.black = false;
    node.parent.black = true;

    // if sibling exists
    if (node.parent.left != null) {
      node.parent.left.black = false;
    }
    return;
  }

  public void rightRotate(Node<K,V> node) {
    Node<K,V> temp = node.left;
    node.left = temp.right;

    // if node's left child not null then:
    //  * left Child is true
    //  * update left Child's parent pointer
    if (node.left != null) {
      node.left.isLeftChild = true;
      node.left.parent = node;
    }

    // we are at root node
    if (node.parent == null) {
      root = temp;
      temp.parent = null;
    }

    // we are NOT at root
    else {

      // update temp parent pointer
      temp.parent = node.parent;

      // check if node is left child
      // temp will swap places with node
      if (node.isLeftChild) {
        temp.isLeftChild = true;
        node.parent.left = temp;
      } else {
        temp.isLeftChild = false;
        node.parent.right = temp;
      }
    }

    // make temp the parent of node
    temp.right = node;
    node.parent = temp;

    // temp's right child (i.e. node) is NO longer a left child
    node.isLeftChild = false;
  }

  public void leftRotate(Node<K,V> node) {
    Node<K,V> temp = node.right;
    node.right = temp.left;

    // update node's right child's parent pointer
    // node's right child is no longer a left child *update*
    if (node.right != null) {
      node.right.parent = node;
      node.right.isLeftChild = false;
    }

    // we are the root node
    if (node.parent == null) {
      root = temp;
      temp.parent = null;
    }

    // we are NOT at the root
    else {

      // make temp's parent pointer point to node's parent
      temp.parent = node.parent;

      // temp is taking node's place
      if (node.isLeftChild) {
        temp.isLeftChild = true;
        temp.parent.left = temp;
      } else {
        temp.isLeftChild = false;
        temp.parent.right = temp;
      }
    }

    // temp's left child is the node
    temp.left = node;

    // node is a left child
    node.isLeftChild = true;

    // parent points to temp now
    node.parent = temp;
  }

  public void leftRightRotate(Node<K,V> node) {
    leftRotate(node.left);
    rightRotate(node);
  }

  public void rightLeftRotate(Node<K,V> node) {
    rightRotate(node.right);
    leftRotate(node);
  }

  public int height() {
    if (root == null) {
      return 0;
    }
    return height(root) - 1;
  }

  public int height(Node<K,V> node) {
    if (node == null) {
      return 0;
    }

    int leftHeight = height(node.left) + 1;
    int rightHeight = height(node.right) + 1;

    return (leftHeight > rightHeight) ? leftHeight : rightHeight;
  }

  public int blackNodes(Node<K,V> node) {
    if (node == null) {
      return 1;
    }

    int rightBlackNodes = blackNodes(node.right);
    int leftBlackNodes = blackNodes(node.left);

    if (rightBlackNodes != leftBlackNodes) {
      // throw an error
      // or fix the tree
    }

    if (node.black) {
      leftBlackNodes++;
    }

    return leftBlackNodes;

    }
  }
}

/*
*/
